// ライブラリ・ヘッダ
#include <functional>
#include "DxLib.h"

#include"Cannon.h"
#include "../../Actor/Actor.h"
#include "../Detector.h"
#include "../../Component/Transform.h"
#include "../Bullet.h"
#include "../HomingBullet.h"
#include "../../Component/ModelRenderer.h"
#include "../../Component/PhysicsCollider.h"
#include "../../Component/Sound.h"

// コンストラクタ
Cannon::Cannon(Actor* owner, int hp, BulletParameters bullet_params)
	:EnemyBase(owner, hp, bullet_params.damage), m_bulletParams(bullet_params)
{
	// 検知判定の生成
	p_detector = new Actor(owner->GetGame());
	Transform* tr = owner->GetComponent<Transform>();
	new Detector(p_detector, tr->GetPosition(), m_detectionRadius, ActorLayer::Player,
		[this](Actor* p_player) { this->DetectPlayer(p_player); }, this);

	// 時間設定
	m_countStartTime = (float)GetNowCount() / 1000.0f;
}

// デストラクタ
Cannon::~Cannon()
{
	Detector* detector = p_detector->GetComponent<Detector>();

	if (detector != nullptr)
	{
		detector->KillParent();
	}
}

// プレイヤーを検知したときに呼ばれる
void Cannon::DetectPlayer(Actor* p_player)
{
	//printfDx("どこにおるんぢゃワレェ\n");

	// クールタイムが終わったら攻撃
	float current_time = (float)GetNowCount() / 1000.0f;
	if (current_time - m_countStartTime > m_ct)
	{
		m_countStartTime = current_time;

		Attack(p_player);
	}
}

// 攻撃
void Cannon::Attack(Actor* target)
{
	// 自身とターゲットのトランスフォーム取得
	Transform* my_tr = m_owner->GetComponent<Transform>();
	Transform* target_tr = target->GetComponent<Transform>();

	// 座標とベクトルの取得
	VECTOR my_pos = my_tr->GetPosition();
	VECTOR shoot_vec = VNorm(VSub(target_tr->GetPosition(), my_pos));

	// 内積を使って正面の判断
	PhysicsCollider* pcComp = m_owner->GetComponent<PhysicsCollider>();
	VECTOR up_vec = pcComp->GetDirection(VGet(0.0f, 1.0f, 0.0f));

	float dot = VDot(shoot_vec, up_vec);
	if (dot > 0)
	{
		// 弾生成
		switch (m_bulletParams.bulletType)
		{
		case BulletType::Normal:
			CreateNormalBullet(shoot_vec, my_pos);
			break;

		case BulletType::Homing:
			CreateHomingBullet(shoot_vec, my_pos, target);
			break;

		default:
			break;
		}
	}
}

// 通常弾の生成
void Cannon::CreateNormalBullet(VECTOR vec, VECTOR pos)
{
	vec = VScale(vec, m_projectileSpeed);

	// 弾の生成
	Actor* bullet = new Actor(m_owner->GetGame());
	bullet->SetLayer(ActorLayer::EnemyBullet);

	Transform* bullet_tr = new Transform(bullet);
	bullet_tr->SetPosition(pos);

	ModelRenderer* bullet_renderer = new ModelRenderer(bullet);
	bullet_renderer->SetModelHandle(m_bulletParams.modelHandle);
	bullet_renderer->SetScale(VGet(0.1f, 0.1f, 0.1f));

	bullet_renderer->SetDiffuse(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
	bullet_renderer->SetSpecular(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
	bullet_renderer->SetEmissive(GetColorF(1.0f, 0.0f, 0.0f, 1.0f));
	bullet_renderer->SetAmbient(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
	bullet_renderer->SetSpecularPower(0.0f);

	BulletParameters bullet_params = m_bulletParams;
	bullet_params.velocity = vec;
	new Bullet(bullet, bullet_params);

	Sound* se = m_owner->GetComponent<Sound>();
	se->PlaySE(SE::Fighter_Shot);
}

// 追尾弾の生成
void Cannon::CreateHomingBullet(VECTOR vec, VECTOR pos, Actor* target)
{
	vec = VScale(vec, m_projectileSpeed);

	// 弾の生成
	Actor* bullet = new Actor(m_owner->GetGame());
	bullet->SetLayer(ActorLayer::EnemyBullet);

	Transform* bullet_tr = new Transform(bullet);
	bullet_tr->SetPosition(pos);

	ModelRenderer* bullet_renderer = new ModelRenderer(bullet);
	bullet_renderer->SetModelHandle(m_bulletParams.modelHandle);
	bullet_renderer->SetScale(VGet(0.1f, 0.1f, 0.1f));

	bullet_renderer->SetDiffuse(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
	bullet_renderer->SetSpecular(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
	bullet_renderer->SetEmissive(GetColorF(1.0f, 0.0f, 0.0f, 1.0f));
	bullet_renderer->SetAmbient(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
	bullet_renderer->SetSpecularPower(0.0f);

	BulletParameters bullet_params = m_bulletParams;
	bullet_params.velocity = vec;
	new HomingBullet(bullet, bullet_params, target);

	Sound* se = m_owner->GetComponent<Sound>();
	se->PlaySE(SE::Fighter_Shot);
}

// クールタイムのセット
void Cannon::SetCt(float ct)
{
	m_ct = ct;
}