// ライブラリ・ヘッダ
#include "Fighter.h"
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

	// 自身が使用する画面範囲の設定
	m_cameraParams.dispAreaMin.x = ((m_playerNum - 1) % 2) * Screen::Width / 2;
	m_cameraParams.dispAreaMax.x = m_cameraParams.dispAreaMin.x + Screen::Width / 2;

	m_cameraParams.dispAreaMin.y = ((m_playerNum - 1) / 2) * Screen::Height / 2;
	m_cameraParams.dispAreaMax.y = m_cameraParams.dispAreaMin.y + Screen::Height / 2;

	m_cameraParams.dispCenter.x = m_cameraParams.dispAreaMin.x + Screen::Width / 4;
	m_cameraParams.dispCenter.y = m_cameraParams.dispAreaMin.y + Screen::Height / 4;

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

	//new Manual(owner);
	//new Automatic(owner);

	// カメラのアクター生成
	p_myCamera = new Actor(owner->GetGame());
	Camera* camera = new Camera(p_myCamera);
	camera->SetDispArea(m_cameraParams.dispAreaMin.x, m_cameraParams.dispAreaMin.y, m_cameraParams.dispAreaMax.x, m_cameraParams.dispAreaMax.y);
	camera->SetDispCenter(m_cameraParams.dispCenter.x, m_cameraParams.dispCenter.y);
	//new ManualCamera(p_myCamera);
	//new AutomaticCamera(p_myCamera);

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
}

// 初期化
void Fighter::Initialize()
{

}

// 更新
void Fighter::Update()
{

}

// 当たり判定
void Fighter::IsContact(Actor* other)
{

}

// 通知を受け取る
void Fighter::OnNotify(EventList event)
{

}

// 移動パラメータの取得
FighterMoveParameters* Fighter::GetMoveParams()
{
	return &m_moveParams;
}

// カメラパラメータの取得
FighterCameraParameters* Fighter::GetCameraParams()
{
	return &m_cameraParams;
}
