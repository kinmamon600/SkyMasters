// ライブラリ・ヘッダ
#include <string>

#include "ControllerSettings.h"
#include "InputManager.h"
#include "ControllerUI.h"
#include "Screen/Screen.h"

// コンストラクタ
ControllerSettings::ControllerSettings(InputManager* manager)
	: p_inputManager(manager)
{
	// 想定されるコントローラ数の取得
	unsigned short expected_num = manager->GetExpectedControllerNum();

	// 使用しない領域をあらかじめ決定済に設定
	for (unsigned short i = expected_num; i < PLAYER_NUM_MAX; ++i)
	{
		m_determinedStates[i] = true;
	}

	// 画像ハンドルの取得
	m_backgroundImgHandle = LoadGraph("../Sprites/FighterPick_Background.png");
	m_operatingInstructionsImgHandle = LoadGraph("../Sprites/UI_OperatingInstructions_ControllerSettings.png");

	for (unsigned short i = 0; i < expected_num; ++i)
	{
		m_frameImgHandles[i] = LoadGraph(("../Sprites/UI_ControllerSettings_Frame" + std::to_string(i + 1) + ".png").c_str());
	}

	m_decisionFrameImgHandle = LoadGraph("../Sprites/UI_ControllerSettings_FrameDecision.png");

	// 枠の表示位置の設定とコントローラのUI表示クラスの生成
	int frame_w = 0, frame_h = 0;
	GetGraphSize(m_decisionFrameImgHandle, &frame_w, &frame_h);

	m_framePositionY = (Screen::Height / 2) - (frame_h / 2);

	for (unsigned short i = 0; i < expected_num; ++i)
	{
		unsigned short area = Screen::Width / expected_num;
		m_framePositionX[i] = (area * i) + (area / 2) - (frame_w / 2);

		p_uis[i] = new ControllerUI(i + 1, m_framePositionX[i], m_framePositionY);
	}
}

// デストラクタ
ControllerSettings::~ControllerSettings()
{
	// 画像ハンドルとUI表示の削除
	DeleteGraph(m_backgroundImgHandle);
	DeleteGraph(m_operatingInstructionsImgHandle);
	DeleteGraph(m_decisionFrameImgHandle);

	for (unsigned short i = 0; i < p_inputManager->GetExpectedControllerNum(); ++i)
	{
		DeleteGraph(m_frameImgHandles[i]);
		delete p_uis[i];
		p_uis[i] = nullptr;
	}
}

// 更新
void ControllerSettings::Update()
{
	// 背景の表示
	DrawGraph(0, 0, m_backgroundImgHandle, FALSE);

	// 操作方法の表示
	DrawGraph(m_operatingInstructionsImgOffset.x, m_operatingInstructionsImgOffset.y, m_operatingInstructionsImgHandle, TRUE);

	// 枠の表示
	for (unsigned short i = 0; i < p_inputManager->GetExpectedControllerNum(); ++i)
	{
		if (m_determinedStates[i])
		{
			DrawGraph(m_framePositionX[i], m_framePositionY, m_decisionFrameImgHandle, TRUE);
		}
		else
		{
			DrawGraph(m_framePositionX[i], m_framePositionY, m_frameImgHandles[i], TRUE);
		}
	}

	for (unsigned short i = 0; i < PLAYER_NUM_MAX; ++i)
	{
		m_replacementFlag[i] = false;
	}

	// 各コントローラの入力を取得
	for (unsigned short i = 0; i < p_inputManager->GetExpectedControllerNum(); ++i)
	{
		if (i >= p_inputManager->GetControllerNum())
		{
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

		// コントローラUI表示
		p_uis[i]->Disp(*(p_inputManager->GetInput(i)));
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
