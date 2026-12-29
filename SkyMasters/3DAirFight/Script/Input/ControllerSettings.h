#ifndef _CONTROLLERSETTINGS_H
#define _CONTROLLERSETTINGS_H

// ライブラリ・ヘッダ
#include "InputManager.h"

/// <summary>
/// コントローラの接続設定管理クラス
/// </summary>
class ControllerSettings
{
public:
	// コンストラクタ
	ControllerSettings(InputManager* manager);

	// デストラクタ
	~ControllerSettings() {}

	// 更新
	void Update();

private:
	// 入力マネージャのポインタ
	InputManager* p_inputManager;

	// 各プレイヤーの決定状態
	bool m_determinedStates[PLAYER_NUM_MAX] = { false, false, false, false };

	// 決定
	bool Determined(unsigned short num);
};

#endif