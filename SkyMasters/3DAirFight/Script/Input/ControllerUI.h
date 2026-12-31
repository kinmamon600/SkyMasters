#ifndef _CONTROLLERUI_H
#define _CONTROLLERUI_H

// ライブラリ・ヘッダ
#include <string>
#include "DxLib.h"
#include "InputManager.h"

// 前方宣言
class ControllerInput;

/// <summary>
/// コントローラの情報・入力状態を表示する
/// コントローラの接続設定画面用であり、コンポーネントによる描画と別
/// </summary>
class ControllerUI
{
public:
	// コンストラクタ
	ControllerUI(unsigned short player_num, unsigned int x, unsigned int y);

	// デストラクタ
	~ControllerUI();

	// 入力状態の描画
	void Disp(const ControllerInput& ctrl_input);

private:
	// 表示の原点座標
	unsigned int m_ox;
	unsigned int m_oy;

	// ボタン入力表示の画像ハンドル(off/on)
	int m_buttonImgHandles[2] = { -1, -1 };

	// トリガ入力表示の画像ハンドル(off/on)
	int m_triggerImgHandles[2] = { -1, -1 };

	// 十字キー入力表示の画像ハンドル(off/on)
	int m_arrowImgHandles[2] = { -1, -1 };

	// ボタン表示範囲半径
	unsigned short m_buttonAreaRadius = 27;

	// スティック表示半径
	unsigned short m_stickAreaRadius = 40;

	// ボタン表示位置オフセット
	unsigned short m_buttonOffsetX[4] = { 90, 140, 300, 350 };
	unsigned short m_buttonOffsetY[4] = { 115, 145, 225, 305 };

	// スティックの描画
	void DispStick(short in_x, short in_y, unsigned short offset_x, unsigned short offset_y);

	// 4ボタンの描画
	void Disp4Button(const ControllerInput& ctrl_input, unsigned short offset_x, unsigned short offset_y);

	// 十字キーの描画
	void DispArrow(const ControllerInput& ctrl_input, unsigned short offset_x, unsigned short offset_y);

	// LRトリガーの描画
	void DispLR(const ControllerInput& ctrl_input);

	// ZLRトリガーの描画
	void DispZLR(const ControllerInput& ctrl_input);
};

#endif