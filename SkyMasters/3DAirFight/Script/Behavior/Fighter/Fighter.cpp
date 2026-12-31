// ライブラリ・ヘッダ
#include <memory>

#include "Fighter.h"
#include "Game/Game.h"
#include "Game/GameManager.h"
#include "Actor/Actor.h"
#include "Screen/Screen.h"
#include "Component/Transform.h"
#include "Component/PhysicsColliderSphere.h"
#include "Component/ModelRenderer.h"
#include "Component/Input.h"
#include "Component/Sound.h"
#include "Component/Camera.h"
#include "Component/SpriteRenderer.h"
#include "Component/BillboardEffect.h"
#include "FighterParameters.h"
#include "FighterMotor.h"
#include "FighterCamera.h"
#include "FighterController.h"
#include "ReticleController.h"
#include "Manual.h"
#include "FighterHPGauge.h"
#include "Behavior/Bullet.h"

// コンストラクタ
Fighter::Fighter(Actor* owner, unsigned short pl_num, MATRIX mat,
	int reticle1_grph, int reticle2_grph, FighterHPGauge* hp_gauge,
	std::vector<int>& explosion_grph)
	: MonoBehavior(owner), m_playerNum(pl_num), p_hpGauge(hp_gauge), m_explosionImgHandles(explosion_grph)
{
	// レイヤー設定
	owner->SetLayer(ActorLayer::Player);

	// パラメータ設定
	FighterMoveParameters move_params = {};
	FighterCameraParameters camera_params = {};

	// 全体プレイヤー人数に合わせて描画領域設定
	switch (m_owner->GetGame()->GetGameManager()->GetPlayerNum())
	{
	case 1:
		camera_params.dispAreaMin.x = 0.0f;
		camera_params.dispAreaMax.x = Screen::Width;

		camera_params.dispAreaMin.y = 0.0f;
		camera_params.dispAreaMax.y = Screen::Height;

		camera_params.dispCenter.x = Screen::Width / 2;
		camera_params.dispCenter.y = Screen::Height / 2;
		break;
	case 2:
		camera_params.dispAreaMin.x = (pl_num - 1) * Screen::Width / 2;
		camera_params.dispAreaMax.x = camera_params.dispAreaMin.x + Screen::Width / 2;

		camera_params.dispAreaMin.y = 0.0f;
		camera_params.dispAreaMax.y = Screen::Height;

		camera_params.dispCenter.x = camera_params.dispAreaMin.x + Screen::Width / 4;
		camera_params.dispCenter.y = Screen::Height / 2;
		break;
	case 3:
	case 4:
		camera_params.dispAreaMin.x = ((pl_num - 1) % 2) * Screen::Width / 2;
		camera_params.dispAreaMax.x = camera_params.dispAreaMin.x + Screen::Width / 2;

		camera_params.dispAreaMin.y = ((pl_num - 1) / 2) * Screen::Height / 2;
		camera_params.dispAreaMax.y = camera_params.dispAreaMin.y + Screen::Height / 2;

		camera_params.dispCenter.x = camera_params.dispAreaMin.x + Screen::Width / 4;
		camera_params.dispCenter.y = camera_params.dispAreaMin.y + Screen::Height / 4;
		break;
	default:
		break;
	}

	// コンポーネントのアタッチ
	Transform* tr = new Transform(owner);
	tr->SetMatrix(mat);

	//new PhysicsColliderCylinder(owner, VGet(0.0f, 0.0f, 0.0f), 2.0f, 0.5f, PhysicsCollider::Active, 1.0f);
	new PhysicsColliderSphere(owner, VGet(0.0f, 0.0f, 0.0f), 2.0f, PhysicsCollider::Active, 1.0f);

	Input* input = new Input(owner);
	input->SetPlayerNum(static_cast<Input::PlayerNum>(m_playerNum - 1));

	new Sound(owner);

	new FighterMotor(owner, move_params);

	// カメラのアクター生成
	p_myCamera = new Actor(owner->GetGame());
	Camera* camera = new Camera(p_myCamera);
	camera->SetDispArea(camera_params.dispAreaMin.x, camera_params.dispAreaMin.y, camera_params.dispAreaMax.x, camera_params.dispAreaMax.y);
	camera->SetDispCenter(camera_params.dispCenter.x, camera_params.dispCenter.y);
	
	new FighterCamera(p_myCamera, owner, camera_params);

	// レティクルのアクター生成と設定
	Actor* reticle1 = new Actor(owner->GetGame());
	Transform* reticle_tr1 = new Transform(reticle1);
	SpriteRenderer* reticle_renderer1 = new SpriteRenderer(reticle1);
	reticle_renderer1->SetGrphHandle(reticle1_grph);

	Actor* reticle2 = new Actor(owner->GetGame());
	Transform* reticle_tr2 = new Transform(reticle2);
	SpriteRenderer* reticleRenderer2 = new SpriteRenderer(reticle2);
	reticleRenderer2->SetGrphHandle(reticle2_grph);

	new ReticleController(owner, reticle1, reticle2, p_myCamera);

	// HPゲージの設定
	hp_gauge->SetPosition(VGet(camera_params.dispAreaMin.x, camera_params.dispAreaMax.y, 0.0f));

	// 初期ステートの設定
	SetState(std::make_unique<Manual>());
}

// 更新
void Fighter::Update()
{
	// 入力の取得(デバッグ用)
	Input* input = m_owner->GetComponent<Input>();

	// スタートボタン押下で復活(デバッグ用)
	if (input->GetButtonDown(Input::Button::START))
	{
		Revival();
	}

	// 既に死んでいたら処理終了
	if (m_dead) { return; }

	// 現在のステートの更新処理を呼ぶ
	if (m_owner->GetComponent<PhysicsCollider>() != nullptr)
	{
		p_myState->Update(m_owner, p_myCamera);
	}
}

// 当たり判定
void Fighter::IsContact(Actor* other)
{
	if (other->GetLayer() == ActorLayer::Terrain || other->GetLayer() == ActorLayer::Enemy || other->GetLayer() == ActorLayer::Player)
	{
		// 地形か敵か味方に当たったら即死
		Die();
	}
	else if (other->GetLayer() == ActorLayer::EnemyBullet)
	{
		// 既に死んでいたら処理終了
		if (m_dead) { return; }

		// 敵弾に当たったらダメージ
		Bullet* bullet = other->GetComponent<Bullet>();
		if (bullet == nullptr) { return; }

		m_hp -= bullet->GetDamage();

		// ヒットポイントが0になったら死亡処理
		if (m_hp < 1)
		{
			Die();
			return;
		}

		// HPの減少をゲージに反映
		UpdateHPGauge();

		// カメラを揺らす
		FighterCamera* fighter_cam = p_myCamera->GetComponent<FighterCamera>();
		fighter_cam->ToShake();
	}
}

// 通知を受け取る
void Fighter::OnNotify(EventList event)
{

}

// ステートの設定
void Fighter::SetState(std::unique_ptr<FighterController> state)
{
	// 既存の状態があれば終了処理を呼ぶ
	if (p_myState)
	{
		p_myState->Exit(m_owner, p_myCamera);
		p_myState.reset();
	}

	// 新しい状態をmoveで受け取る
	p_myState = std::move(state);

	// 新しい状態の開始処理を呼ぶ
	p_myState->Enter(m_owner, p_myCamera);
}

// パーツの追加
void Fighter::AddParts(Actor* parts)
{
	p_myParts.push_back(parts);
}

// カメラアクターの取得
Actor* Fighter::GetCameraActor() const
{
	return p_myCamera;
}

// 復活座標の設定
void Fighter::SetRevivalPosition(VECTOR pos)
{
	m_revivalPosition = pos;
}

// 復活
void Fighter::Revival()
{
	// 死亡状態なら処理続行
	if (!m_dead) { return; }

	// 座標・回転の設定
	Transform* tr = m_owner->GetComponent<Transform>();
	tr->SetPosition(m_revivalPosition);
	tr->SetRotation(VGet(0.0f, 0.0f, 0.0f));

	// 自身の表示
	ModelRenderer* fighter_mr = m_owner->GetComponent<ModelRenderer>();
	fighter_mr->SetIsVisible(true);

	// 自身のパーツの表示
	for (auto parts : p_myParts)
	{
		ModelRenderer* parts_mr = parts->GetComponent<ModelRenderer>();
		parts_mr->SetIsVisible(true);
	}

	// 当たり判定の再設定
	new PhysicsColliderSphere(m_owner, VGet(0.0f, 0.0f, 0.0f), 2.0f, PhysicsCollider::Active, 1.0f);

	// 初期ステートの設定
	SetState(std::make_unique<Manual>());

	// ヒットポイントの設定
	m_hp = m_hpMax;
	UpdateHPGauge();

	// 自機制御クラスの初期化
	FighterMotor* motor = m_owner->GetComponent<FighterMotor>();
	motor->InitMotor();

	// 死亡状態の解除
	m_dead = false;
}

// 死んでいるかの状態取得
bool Fighter::GetDead() const
{
	return m_dead;
}

// 死亡処理
void Fighter::Die()
{
	// 既に死んでいたら処理終了
	if (m_dead) { return; }
	m_dead = true;

	// HPの減少
	m_hp = 0;
	UpdateHPGauge();

	// 爆発音の再生
	Sound* sound = m_owner->GetComponent<Sound>();
	sound->PlaySE(SE::Explosion);

	// 爆発エフェクトの生成
	Actor* explosion = new Actor(m_owner->GetGame());
	Transform* my_tr = m_owner->GetComponent<Transform>();
	BillboardEffect* ef = new BillboardEffect(explosion, my_tr->GetPosition(), m_explosionImgHandles);
	ef->SetSize(70.0f);

	// カメラを揺らす
	FighterCamera* fighter_cam = p_myCamera->GetComponent<FighterCamera>();
	fighter_cam->ToShake(120, 12);

	// レティクルの非表示
	ReticleController* reticle_ctrl = m_owner->GetComponent<ReticleController>();
	reticle_ctrl->HiddenReticle();

	// 自身のパーツの非表示化
	for (auto parts : p_myParts)
	{
		ModelRenderer* parts_mr = parts->GetComponent<ModelRenderer>();
		parts_mr->SetIsVisible(false);
	}

	// 自身の非表示化
	ModelRenderer* fighter_mr = m_owner->GetComponent<ModelRenderer>();
	fighter_mr->SetIsVisible(false);

	// 当たり判定の削除
	m_owner->RemoveComponent(m_owner->GetComponent<PhysicsCollider>());

	// 死亡を通知
	Notify(EventList::FighterDead);
}

// HPゲージの表示更新
void Fighter::UpdateHPGauge()
{
	p_hpGauge->UpdateHPGauge((float)m_hp / (float)m_hpMax);
}
