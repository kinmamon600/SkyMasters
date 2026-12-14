// ライブラリ・ヘッダ
#include "SpinningDive.h"
#include "World/WorldSettings.h"
#include "Actor/Actor.h"
#include "Manual.h"
#include "ReticleController.h"
#include "Fighter.h"
#include "FighterMotor.h"
#include "FighterCamera.h"
#include "Component/Transform.h"
#include "Component/Input.h"

// 処理の開始
void SpinningDive::Enter(Actor* p_fighter, Actor* p_camera)
{
	// 速度を最低に
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	motor->SetTargetSpeedMin();

	// レティクル非表示
	ReticleController* reticle_ctrl = p_fighter->GetComponent<ReticleController>();
	reticle_ctrl->HiddenReticle();
}

// 更新
void SpinningDive::Update(Actor* p_fighter, Actor* p_camera)
{
	// コンポーネントの取得
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	FighterCamera* camera = p_camera->GetComponent<FighterCamera>();

	// 入力の取得
	Input* input = p_fighter->GetComponent<Input>();

	// エリア判定
	Transform* fighter_tr = p_fighter->GetComponent<Transform>();
	VECTOR pos = fighter_tr->GetPosition();

	// エリア判定
	float area_height10 = WorldSettings::WorldLength * 0.2f;

	// 地面付近
	if (pos.y < WorldSettings::FloorHeight + area_height10)
	{
		Fighter* fighter = p_fighter->GetComponent<Fighter>();
		fighter->SetState(std::make_unique<Manual>());
	}

	// マニュアル飛行関数を流用してきりもみ回転
	motor->SpinningDive(1);
	//camera->Manual(value.x, value.y);
}

// 処理の終了
void SpinningDive::Exit(Actor* p_fighter, Actor* p_camera)
{
	// 速度を通常に
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	motor->SetTargetSpeedDefault();
}
