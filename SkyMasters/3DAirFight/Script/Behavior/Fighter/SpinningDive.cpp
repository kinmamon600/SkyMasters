// ライブラリ・ヘッダ
#include "SpinningDive.h"
#include "Manual.h"
#include "ReticleController.h"
#include "Fighter.h"
#include "FighterMotor.h"
#include "FighterCamera.h"
#include "World/WorldSettings.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"
#include "Component/Input.h"

// 処理の開始
void SpinningDive::Enter(Actor* p_fighter, Actor* p_camera)
{
	// 速度を最低に
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	motor->SetTargetSpeedMin();
}

// 更新
void SpinningDive::Update(Actor* p_fighter, Actor* p_camera)
{
	// コンポーネントの取得
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	FighterCamera* camera = p_camera->GetComponent<FighterCamera>();

	// 入力の取得
	Input* input = p_fighter->GetComponent<Input>();

	// ステップに合わせて処理分岐
	switch (m_step)
	{
	case SpinningDiveStep::SetUp:
	{
		bool neutral = motor->ReturnNeutral();
		if (neutral && (motor->GetSpeed() <= motor->GetParameters()->minSpeed))
		{
			// ロールによる傾きに遷移
			m_step = SpinningDiveStep::ToLean;
			motor->SpinningDiveToLean(1);
		}

		// カメラ設定
		m_cameraCorrectionY = camera->TurnSetUp();
	}
		break;

	case SpinningDiveStep::ToLean:
		if (!motor->SpinningDiveToLean(1))
		{
			// スピンに遷移
			m_step = SpinningDiveStep::Spin;
		}
		camera->SpinningDive(m_cameraCorrectionY);
		break;

	case SpinningDiveStep::Spin:
	{
		motor->PitchDownSpin();

		// エリア判定
		Transform* fighter_tr = p_fighter->GetComponent<Transform>();
		VECTOR pos = fighter_tr->GetPosition();

		// エリア判定
		float area_height10 = WorldSettings::WorldLength * 0.2f;

		// 地面付近
		if (pos.y < WorldSettings::FloorHeight + area_height10)
		{
			motor->SetTargetSpeedDefault();
			motor->SetPastTurnDot(2.0f);
			m_step = SpinningDiveStep::Adjust;
		}

		camera->SpinningDive(m_cameraCorrectionY);
	}
		break;

	case SpinningDiveStep::Adjust:
		
		if (!motor->SpinningDiveAdjust(1))
		{
			// マニュアルに遷移
			Fighter* fighter = p_fighter->GetComponent<Fighter>();
			fighter->SetState(std::make_unique<Manual>());
		}

		// カメラ設定
		camera->ChaseCamera();
		break;

	default:
		break;
	}

	// レティクル非表示
	ReticleController* reticle_ctrl = p_fighter->GetComponent<ReticleController>();
	reticle_ctrl->HiddenReticle();
}

// 処理の終了
void SpinningDive::Exit(Actor* p_fighter, Actor* p_camera)
{
	// 速度を通常に
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	motor->SetTargetSpeedDefault();
}
