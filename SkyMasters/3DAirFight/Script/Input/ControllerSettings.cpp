// ライブラリ・ヘッダ
#include "ControllerSettings.h"
#include "InputManager.h"

// コンストラクタ
ControllerSettings::ControllerSettings(InputManager* manager)
	: p_inputManager(manager)
{
	// 使用しない領域をあらかじめ決定済に設定
	for (unsigned short i = manager->GetExpectedControllerNum(); i < PLAYER_NUM_MAX; ++i)
	{
		m_determinedStates[i] = true;
	}

	// 画像ハンドルの取得
	m_backgroundImgHandle = LoadGraph("../Sprites/FighterPick_Background.png");
	m_operatingInstructionsImgHandle = LoadGraph("../Sprites/UI_OperatingInstructions_ControllerSettings.png");
}

// デストラクタ
ControllerSettings::~ControllerSettings()
{
	// 画像ハンドルの削除
	DeleteGraph(m_backgroundImgHandle);
	DeleteGraph(m_operatingInstructionsImgHandle);
}

// 更新
void ControllerSettings::Update()
{
	// 背景の表示
	DrawGraph(0, 0, m_backgroundImgHandle, FALSE);

	// 操作方法の表示
	DrawGraph(m_operatingInstructionsImgOffset.x, m_operatingInstructionsImgOffset.y, m_operatingInstructionsImgHandle, TRUE);

	for (unsigned short i = 0; i < PLAYER_NUM_MAX; ++i)
	{
		m_replacementFlag[i] = false;
	}

	// 各コントローラの入力を取得
	for (unsigned short i = 0; i < p_inputManager->GetExpectedControllerNum(); ++i)
	{
		if (i >= p_inputManager->GetControllerNum())
		{
			DrawFormatString(128, 16 + (32 * i), GetColor(0, 0, 255), "%dP : コントローラーを接続してください", i + 1);
			continue;
		}

		// 決定
		if (p_inputManager->GetButtonDown(i, InputManager::Button::EAST))
		{
			if (Determined(i)) { return; }
		}

		// キャンセル
		if (p_inputManager->GetButtonDown(i, InputManager::Button::SOUTH))
		{
			m_determinedStates[i] = false;
		}

		// 入れ替え
		if (!m_replacementFlag[i])
		{
			if (p_inputManager->GetButtonDown(i, InputManager::Button::R))
			{
				Replacement(i, 1);
			}

			if (p_inputManager->GetButtonDown(i, InputManager::Button::L))
			{
				Replacement(i, -1);
			}
		}

		// 画面表示
		if (m_determinedStates[i])
		{
			DrawFormatString(128, 16 + (32 * i), GetColor(255, 0, 0), "%dP : OK！", i + 1);
		}
		else
		{
			DrawFormatString(128, 16 + (32 * i), GetColor(0, 0, 0), "%dP : ボタンで決定", i + 1);
		}

		// コントローラ種類の表示
		switch (p_inputManager->GetController(i))
		{
		case DX_PADTYPE_XBOX_360:
		case DX_PADTYPE_XBOX_ONE:
			DrawString(128, 32 + (32 * i), "XBOX", GetColor(0, 0, 0));
			break;

		case DX_PADTYPE_DUAL_SHOCK_3:
		case DX_PADTYPE_DUAL_SHOCK_4:
		case DX_PADTYPE_DUAL_SENSE:
			DrawString(128, 32 + (32 * i), "PS", GetColor(0, 0, 0));
			break;

		case DX_PADTYPE_SWITCH_JOY_CON_L:
			DrawString(128, 32 + (32 * i), "JL", GetColor(0, 0, 0));
			break;

		case DX_PADTYPE_SWITCH_JOY_CON_R:
			DrawString(128, 32 + (32 * i), "JR", GetColor(0, 0, 0));
			break;

		case DX_PADTYPE_SWITCH_PRO_CTRL:
		case DX_PADTYPE_SWITCH_HORI_PAD:
			DrawString(128, 32 + (32 * i), "SWITCH", GetColor(0, 0, 0));
			break;

		case DX_PADTYPE_OTHER:
			DrawString(128, 32 + (32 * i), "Other", GetColor(0, 0, 0));
			break;

		default:
			break;
		}
	}
}

// 決定
bool ControllerSettings::Determined(unsigned short num)
{
	m_determinedStates[num] = true;

	// 全プレイヤーが決定済なら通常処理に復帰
	bool determined = true;
	for (bool d : m_determinedStates)
	{
		determined = (determined && d);
	}

	if (determined)
	{
		p_inputManager->FinishControllerSettings();
	}

	return determined;
}

// 入れ替え
void ControllerSettings::Replacement(unsigned short num, short direction)
{
	if (m_determinedStates[num]) { return; }

	short controller_num = p_inputManager->GetControllerNum();
	short target = (num + direction + controller_num) % controller_num;

	while (true)
	{
		if (num == target) { return; }
		if (!m_determinedStates[target]) { break; }

		target = (target + direction + controller_num) % controller_num;
	}

	p_inputManager->ReplacementControllerInput(num, target);
	m_replacementFlag[target] = true;
}
