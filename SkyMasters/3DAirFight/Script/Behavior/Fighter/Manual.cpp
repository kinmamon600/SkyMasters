// ライブラリ・ヘッダ
#include <cmath>

#include "World/WorldSettings.h"

#include "Actor/Actor.h"
#include "Manual.h"
#include "Turn.h"
#include "SpinningDive.h"
#include "Fighter.h"
#include "FighterMotor.h"
#include "FighterCamera.h"
#include "Component/Transform.h"
#include "Component/Input.h"

// 処理の開始
void Manual::Enter(Actor* p_fighter, Actor* p_camera)
{

}

// 更新
void Manual::Update(Actor* p_fighter, Actor* p_camera)
{
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	FighterCamera* camera = p_camera->GetComponent<FighterCamera>();

	// エリア判定
	Transform* fighter_tr = p_fighter->GetComponent<Transform>();
	VECTOR pos = fighter_tr->GetPosition();

	float xz_size = std::sqrt(pos.x * pos.x + pos.z * pos.z);

	// XZ方向にエリア外なら自動的にターン
	if (xz_size >= WorldSettings::WorldRadius * 0.9f)
	{
		motor->SetAutomaticDirection(GetTurnDirection(pos.y));

		Fighter* fighter = p_fighter->GetComponent<Fighter>();
		fighter->SetState(std::make_unique<Turn>());
	}

	// マニュアル飛行
	VECTOR value = motor->ManualFlight();
	camera->Manual(value.x, value.y);

	// 入力の取得
	Input* input = p_fighter->GetComponent<Input>();

	// ブレーキ・ブースト
	if (input->GetButton(Input::Button::L))
	{
		// ブレーキ
		motor->SetTargetSpeedMin();

		// オートマチック制御
		motor->SetAutomaticDirection(GetTurnDirection(pos.y));

		Fighter* fighter = p_fighter->GetComponent<Fighter>();
		fighter->SetState(std::make_unique<Turn>());
	}
	else if (input->GetButton(Input::Button::R))
	{
		// ブースト
		motor->SetTargetSpeedMax();
	}
	else
	{
		motor->SetTargetSpeedDefault();
	}
}

// 処理の終了
void Manual::Exit(Actor* p_fighter, Actor* p_camera)
{

}

// ターンの向きを取得
short Manual::GetTurnDirection(float y)
{
	float height_center = (WorldSettings::WorldLength - WorldSettings::FloorHeight) / 2.0f + WorldSettings::FloorHeight;

	if (y < height_center)
	{
		return 1;
	}
	else
	{
		return -1;
	}
}
