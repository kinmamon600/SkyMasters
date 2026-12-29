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
}

// 更新
void ControllerSettings::Update()
{
	// 各コントローラの入力を取得
	for (unsigned short i = 0; i < p_inputManager->GetExpectedControllerNum(); ++i)
	{
		if (i >= p_inputManager->GetControllerNum())
		{
			DrawFormatString(128, 16 + (32 * i), GetColor(0, 0, 255), "%dP : コントローラーを接続してください", i + 1);
			continue;
		}

		if (p_inputManager->GetButtonDown(i, InputManager::Button::EAST))
		{
			if (Determined(i)) { return; }
		}

		if (p_inputManager->GetButtonDown(i, InputManager::Button::SOUTH))
		{
			m_determinedStates[i] = false;
		}

		if (m_determinedStates[i])
		{
			DrawFormatString(128, 16 + (32 * i), GetColor(255, 255, 0), "%dP : OK！", i + 1);
		}
		else
		{
			DrawFormatString(128, 16 + (32 * i), GetColor(255, 255, 255), "%dP : ボタンで決定", i + 1);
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
