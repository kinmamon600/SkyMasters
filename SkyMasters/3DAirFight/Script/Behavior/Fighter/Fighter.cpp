// ライブラリ・ヘッダ
#include <memory>

#include "Fighter.h"
#include "FighterParameters.h"
#include "FighterMotor.h"
#include "FighterCamera.h"
#include "FighterController.h"
#include "Manual.h"
#include "Actor/Actor.h"
#include "Screen/Screen.h"
#include "Component/Transform.h"
#include "Component/PhysicsColliderSphere.h"
#include "Component/ModelRenderer.h"
#include "Component/Input.h"
#include "Component/Sound.h"
#include "Component/Camera.h"
#include "Component/UIRenderer.h"

// コンストラクタ
Fighter::Fighter(Actor* owner, unsigned short pl_num, MATRIX mat, FighterData* body_data, FighterData* wing_data, FighterData* diffuser_data)
	: MonoBehavior(owner)
{
	// レイヤー設定
	owner->SetLayer(ActorLayer::Player);

	// パラメータ設定
	FighterMoveParameters move_params = {};
	FighterCameraParameters camera_params = {};

	// 自身が使用する画面範囲の設定
	camera_params.dispAreaMin.x = ((m_playerNum - 1) % 2) * Screen::Width / 2;
	camera_params.dispAreaMax.x = camera_params.dispAreaMin.x + Screen::Width / 2;

	camera_params.dispAreaMin.y = ((m_playerNum - 1) / 2) * Screen::Height / 2;
	camera_params.dispAreaMax.y = camera_params.dispAreaMin.y + Screen::Height / 2;

	camera_params.dispCenter.x = camera_params.dispAreaMin.x + Screen::Width / 4;
	camera_params.dispCenter.y = camera_params.dispAreaMin.y + Screen::Height / 4;

	// コンポーネントのアタッチ
	Transform* tr = new Transform(owner);
	tr->SetMatrix(mat);

	//new PhysicsColliderCylinder(owner, VGet(0.0f, 0.0f, 0.0f), 2.0f, 0.5f, PhysicsCollider::Active, 1.0f);
	new PhysicsColliderSphere(owner, VGet(0.0f, 0.0f, 0.0f), 2.0f, PhysicsCollider::Active, 1.0f);

	ModelRenderer* model_renderer = new ModelRenderer(owner);
	model_renderer->SetModelHandle(MV1LoadModel("../3DModel/testFighter.mv1"));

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

	// レティクルのアクター生成
	p_myReticle1 = new Actor(owner->GetGame());
	Transform* reticle_tr1 = new Transform(p_myReticle1);
	reticle_tr1->SetScale(VGet(0.1f, 0.1f, 0.1f));
	UIRenderer* reticleRenderer1 = new UIRenderer(p_myReticle1);
	//reticleRenderer1->SetGrphHandle(reticle);

	p_myReticle2 = new Actor(owner->GetGame());
	Transform* reticle_tr2 = new Transform(p_myReticle2);
	reticle_tr2->SetScale(VGet(0.05f, 0.05f, 0.05f));
	UIRenderer* reticleRenderer2 = new UIRenderer(p_myReticle2);
	//reticleRenderer2->SetGrphHandle(reticle);

	// 初期ステートの設定
	SetState(std::make_unique<Manual>());
}

// 初期化
void Fighter::Initialize()
{

}

// 更新
void Fighter::Update()
{
	// 現在のステートの更新処理を呼ぶ
	p_myState->Update(m_owner, p_myCamera);
}

// 当たり判定
void Fighter::IsContact(Actor* other)
{

}

// 通知を受け取る
void Fighter::OnNotify(EventList event)
{

}

// ステートの設定
void Fighter::SetState(std::unique_ptr<FighterController> state)
{
	FighterMotor* motor = m_owner->GetComponent<FighterMotor>();
	FighterCamera* fighter_cam = p_myCamera->GetComponent<FighterCamera>();

	// 既存の状態があれば終了処理を呼ぶ
	if (p_myState)
	{
		p_myState->Exit(motor, fighter_cam);
	}

	// 新しい状態をmoveで受け取る
	p_myState = std::move(state);

	// 新しい状態の開始処理を呼ぶ
	p_myState->Enter(motor, fighter_cam);
}
