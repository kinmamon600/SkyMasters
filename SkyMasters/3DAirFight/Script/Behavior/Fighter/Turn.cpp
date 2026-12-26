// ライブラリ・ヘッダ
#include <cmath>

#include "World/WorldSettings.h"
#include "Actor/Actor.h"
#include "Turn.h"
#include "Manual.h"
#include "Fighter.h"
#include "FighterMotor.h"
#include "FighterCamera.h"
#include "ReticleController.h"
#include "Component/Transform.h"

// 処理の開始
void Turn::Enter(Actor* p_fighter, Actor* p_camera)
{
	// コンポーネントの取得
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	FighterCamera* camera = p_camera->GetComponent<FighterCamera>();

	// 速度と視野角を設定
	motor->SetTargetSpeedMin();
	camera->SetTargetFovDefault();
}

// 更新
void Turn::Update(Actor* p_fighter, Actor* p_camera)
{
	// コンポーネントの取得
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	FighterCamera* camera = p_camera->GetComponent<FighterCamera>();

	// レティクルを非表示に
	ReticleController* reticle_ctrl = p_fighter->GetComponent<ReticleController>();
	reticle_ctrl->HiddenReticle();

	// ステップに合わせて制御
	switch (m_step)
	{
	case Turn::TurnStep::SetUp:
	{
		bool neutral = motor->ReturnNeutral();
		if (neutral && (motor->GetSpeed() <= motor->GetParameters()->minSpeed))
		{
			// ターン方向の取得
			Transform* tr = p_fighter->GetComponent<Transform>();
			m_direction = GetTurnDirection(tr->GetPosition().y);

			// ピッチ方向ターンに遷移
			m_step = Turn::TurnStep::Pitch;
			motor->SetPastTurnDot(2.0f);
			motor->PitchTurn(m_direction);
		}

		// カメラ設定
		m_cameraCorrectionY = camera->TurnSetUp();
	}
		break;

	case Turn::TurnStep::Pitch:
		if (!motor->PitchTurn(m_direction))
		{
			m_step = Turn::TurnStep::Roll;
			motor->SetPastTurnDot(2.0f);
			motor->RollTurn();
			motor->SetTargetSpeedDefault();
		}

		// カメラ設定
		camera->TurnPitch(m_cameraCorrectionY);
		break;

	case Turn::TurnStep::Roll:
	{
		// エリア判定
		Transform* fighter_tr = p_fighter->GetComponent<Transform>();
		VECTOR pos = fighter_tr->GetPosition();

		float xz_size = std::sqrt(pos.x * pos.x + pos.z * pos.z);

		if (!motor->RollTurn() && xz_size < WorldSettings::WorldRadius * 0.9f)
		{
			Fighter* fighter = p_fighter->GetComponent<Fighter>();
			fighter->SetState(std::make_unique<Manual>());
		}

		// カメラ設定
		camera->TurnRoll();
	}
		break;

	default:
		break;
	}

	camera->TurnFixation();
}

// 処理の終了
void Turn::Exit(Actor* p_fighter, Actor* p_camera)
{
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	motor->SetTargetSpeedDefault();
}

// ターンの向きを取得
short Turn::GetTurnDirection(float y)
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
