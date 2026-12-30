#ifndef _CONTROLLERSETTINGS_H
#define _CONTROLLERSETTINGS_H

// ライブラリ・ヘッダ
#include <array>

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
	~ControllerSettings();

	// 更新
	void Update();

private:
	// 入力マネージャのポインタ
	InputManager* p_inputManager;

	// 各プレイヤーの決定状態
	std::array<bool, PLAYER_NUM_MAX> m_determinedStates = { false, false, false, false };

	// 入れ替え入力のフラグ
	std::array<bool, PLAYER_NUM_MAX> m_replacementFlag = { false, false, false, false };

	// 背景画像のハンドル
	int m_backgroundImgHandle = -1;

	// 操作方法画像のハンドル
	int m_operatingInstructionsImgHandle = -1;

	// 操作方法画像の表示位置オフセット
	VECTOR m_operatingInstructionsImgOffset = VGet(0, 940, 0);

	// 決定
	bool Determined(unsigned short num);

	// 入れ替え
	void Replacement(unsigned short num, short direction);
};

#endif