// ライブラリ・ヘッダ
#include "Actor/Actor.h"
#include "Turn.h"
#include "Manual.h"
#include "Fighter.h"
#include "FighterMotor.h"
#include "FighterCamera.h"

// 処理の開始
void Turn::Enter(Actor* p_fighter, Actor* p_camera)
{
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	FighterCamera* camera = p_camera->GetComponent<FighterCamera>();

	// 速度と視野角を設定
	motor->SetTargetSpeedMin();
	camera->SetTargetFovRatio(0.0f);
}

// 更新
void Turn::Update(Actor* p_fighter, Actor* p_camera)
{
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	FighterCamera* camera = p_camera->GetComponent<FighterCamera>();

	// ステップに合わせて制御
	switch (m_step)
	{
	case Turn::TurnStep::SetUp:
		if (motor->ReturnNeutral())
		{
			m_step = Turn::TurnStep::PitchTurn;
			motor->SetPastTurnDot(2.0f);
			motor->PitchTurn();
		}
		break;

	case Turn::TurnStep::PitchTurn:
		if (!motor->PitchTurn())
		{
			m_step = Turn::TurnStep::RollTurn;
			motor->SetPastTurnDot(2.0f);
			motor->RollTurn();
			motor->SetTargetSpeedDefault();
		}
		break;

	case Turn::TurnStep::RollTurn:
		if (!motor->RollTurn())
		{
			Fighter* fighter = p_fighter->GetComponent<Fighter>();
			fighter->SetState(std::make_unique<Manual>());
		}
		break;

	default:
		break;
	}
}

// 処理の終了
void Turn::Exit(Actor* p_fighter, Actor* p_camera)
{

}
