// ライブラリ・ヘッダ
#include <cmath>

#include "ReticleController.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"
#include "Component/PhysicsCollider.h"
#include "Component/SpriteRenderer.h"
#include "Component/Camera.h"

// コンストラクタ
ReticleController::ReticleController(Actor* owner, Actor* reticle1, Actor* reticle2, Actor* cam_act)
	: MonoBehavior(owner), p_myCameraActor(cam_act)
{
	// レティクルのアクター取得
	p_myReticles[0] = reticle1;
	p_myReticles[1] = reticle2;
}

// デストラクタ
// レティクルの消去も行う
ReticleController::~ReticleController()
{
	p_myReticles[0]->SetState(Actor::EDead);
	p_myReticles[1]->SetState(Actor::EDead);
}

// レティクルの表示
void ReticleController::DispReticle()
{
	// 自機のコンポーネントの取得
	Transform* fighter_tr = m_owner->GetComponent<Transform>();
	PhysicsCollider* fighter_pc = m_owner->GetComponent<PhysicsCollider>();

	// カメラのコンポーネントの取得
	Camera* camera = p_myCameraActor->GetComponent<Camera>();

	// 自機の前方向ベクトルの取得
	VECTOR forward = fighter_pc->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	for (unsigned short i = 0; i < 2; ++i)
	{
		// レティクルのコンポーネントの取得
		Transform* reticle_tr = p_myReticles[i]->GetComponent<Transform>();
		SpriteRenderer* renderer = p_myReticles[i]->GetComponent<SpriteRenderer>();
		renderer->SetIsVisible(true);

		// レティクルの座標の算出
		VECTOR pos = camera->ConvPos2Disp(VAdd(fighter_tr->GetPosition(), VScale(forward, m_reticleDistance[i])));
	
		// 範囲外の時は原点に
		if (pos.z < 0.0f || pos.z > 1.0f)
		{
			pos.x = 0.0f;
			pos.y = 0.0f;
		}

		// レティクルの2D座標設定
		reticle_tr->SetPosition(VGet(pos.x, pos.y, 0.0f));

		if (i == 0) { continue; }

		// レティクルを回転
		VECTOR world_up = VGet(0.0f, 1.0f, 0.0f);
		VECTOR up = fighter_pc->GetDirection(world_up);
		VECTOR r = VSub(world_up, VScale(forward, VDot(world_up, forward)));
		VECTOR u = VSub(up, VScale(forward, VDot(up, forward)));
		float theta = std::atan2(VDot(forward, VCross(r, u)), VDot(r, u));
		reticle_tr->SetRotation(VGet(0.0f, 0.0f, -theta * (180.0f / DX_PI)));
	}
}

// レティクルの非表示
void ReticleController::HiddenReticle()
{
	for (unsigned short i = 0; i < 2; ++i)
	{
		SpriteRenderer* renderer = p_myReticles[i]->GetComponent<SpriteRenderer>();
		renderer->SetIsVisible(false);
	}
}

// レティクルの画面上表示位置の取得
VECTOR ReticleController::GetReticleDispPosition(unsigned short num)
{
	Transform* tr = p_myReticles[num]->GetComponent<Transform>();
	return tr->GetPosition();
}
