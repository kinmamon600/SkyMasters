// ライブラリ・ヘッダ
#include <cmath>

#include "World/WorldSettings.h"

#include "Actor/Actor.h"
#include "Manual.h"
#include "ReticleController.h"
#include "Turn.h"
#include "SpinningDive.h"
#include "Fighter.h"
#include "FighterMotor.h"
#include "FighterAttack.h"
#include "FighterCamera.h"
#include "Component/Transform.h"
#include "Component/Input.h"
#include "Input/ControllerInput.h"

// 処理の開始
void Manual::Enter(Actor* p_fighter, Actor* p_camera)
{

}

// 更新
void Manual::Update(Actor* p_fighter, Actor* p_camera)
{
	// コンポーネントの取得
	FighterMotor* motor = p_fighter->GetComponent<FighterMotor>();
	FighterAttack* attack = p_fighter->GetComponent<FighterAttack>();
	FighterCamera* camera = p_camera->GetComponent<FighterCamera>();
	ReticleController* reticle_ctrl = p_fighter->GetComponent<ReticleController>();

	// 入力の取得
	Input* input = p_fighter->GetComponent<Input>();

	// ブレーキ・ブースト
	if (input->GetButton(Input::Button::L))
	{
		// ブレーキ
		motor->SetTargetSpeedMin();

		// 押した瞬間に方向入力があればターン・きりもみに遷移
		if (input->GetButtonDown(Input::Button::L))
		{
			Fighter* fighter = p_fighter->GetComponent<Fighter>();
			if (std::abs(input->GetAnalog(Input::Analog::LY)) > ANALOG_INPUT_MAX / 2.0f)
			{
				fighter->SetState(std::make_unique<Turn>());
			}
			else if(std::abs(input->GetAnalog(Input::Analog::LX)) > ANALOG_INPUT_MAX / 2.0f)
			{
				fighter->SetState(std::make_unique<SpinningDive>());
			}
		}
	}
	else if (input->GetButton(Input::Button::R))
	{
		// ブースト
		motor->SetTargetSpeedMax();
		camera->SetTargetFovMax();
	}
	else
	{
		motor->SetTargetSpeedDefault();
		camera->SetTargetFovDefault();
	}

	// エリア判定
	Transform* fighter_tr = p_fighter->GetComponent<Transform>();
	VECTOR pos = fighter_tr->GetPosition();

	float xz_size = std::sqrt(pos.x * pos.x + pos.z * pos.z);

	// XZ方向にエリア外なら自動的にターン
	if (xz_size >= WorldSettings::WorldRadius * 0.9f)
	{
		Fighter* fighter = p_fighter->GetComponent<Fighter>();
		fighter->SetState(std::make_unique<Turn>());
	}

	// マニュアル飛行
	VECTOR value = motor->ManualFlight((float)(input->GetAnalog(Input::LX)), (float)(input->GetAnalog(Input::LY)));
	camera->Manual(value.x, value.y);

	// レティクル設定
	reticle_ctrl->DispReticle();

	// 攻撃
	attack->UpdateAttack();
}

// 処理の終了
void Manual::Exit(Actor* p_fighter, Actor* p_camera)
{
	
}
