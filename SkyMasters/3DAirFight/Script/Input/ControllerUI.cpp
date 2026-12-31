// ライブラリ・ヘッダ
#include "Screen/Screen.h"
#include "ControllerUI.h"
#include "ControllerInput.h"
#include "ControllerDeviceData.h"

// コンストラクタ
ControllerUI::ControllerUI(unsigned short player_num, unsigned int x, unsigned int y) : m_ox(x), m_oy(y)
{
	// 画像ハンドルの取得
	m_buttonImgHandles[0]  = LoadGraph("../Sprites/UI_ButtonOff.png");
	m_buttonImgHandles[1]  = LoadGraph("../Sprites/UI_ButtonOn.png");

	m_triggerImgHandles[0] = LoadGraph("../Sprites/UI_TriggerOff.png");
	m_triggerImgHandles[1] = LoadGraph("../Sprites/UI_TriggerOn.png");

	m_arrowImgHandles[0]   = LoadGraph("../Sprites/UI_ArrowOff.png");
	m_arrowImgHandles[1]   = LoadGraph("../Sprites/UI_ArrowOn.png");

	// オフセット座標に原点位置を加算
	for (unsigned short i = 0; i < 4; ++i)
	{
		m_buttonOffsetX[i] += x;
		m_buttonOffsetY[i] += y;
	}
}

// デストラクタ
ControllerUI::~ControllerUI()
{
	// 画像ハンドルの削除
	for (unsigned short i = 0; i < 2; ++i)
	{
		DeleteGraph(m_buttonImgHandles[i]);
		DeleteGraph(m_triggerImgHandles[i]);
		DeleteGraph(m_arrowImgHandles[i]);
	}
}

// 入力状態の描画
void ControllerUI::Disp(const ControllerInput& ctrl_input)
{
	// 共通描画
	Disp4Button(ctrl_input, 3, 2);
	DispLR(ctrl_input);

	// コントローラ種類に合わせて描画変更
	switch (ctrl_input.GetControllerType())
	{
	case DX_PADTYPE_XBOX_360:
	case DX_PADTYPE_XBOX_ONE:
	case DX_PADTYPE_SWITCH_PRO_CTRL:
	case DX_PADTYPE_SWITCH_HORI_PAD:
	case DX_PADTYPE_OTHER:
		DispStick(ctrl_input.GetLeftX(), ctrl_input.GetLeftY(), 0, 2);
		DispStick(ctrl_input.GetRightX(), ctrl_input.GetRightY(), 2, 3);
		DispArrow(ctrl_input, 1, 3);
		DispZLR(ctrl_input);
		break;

	case DX_PADTYPE_DUAL_SHOCK_3:
	case DX_PADTYPE_DUAL_SHOCK_4:
	case DX_PADTYPE_DUAL_SENSE:
		DispStick(ctrl_input.GetLeftX(), ctrl_input.GetLeftY(), 1, 3);
		DispStick(ctrl_input.GetRightX(), ctrl_input.GetRightY(), 2, 3);
		DispArrow(ctrl_input, 0, 2);
		DispZLR(ctrl_input);
		break;

	case DX_PADTYPE_SWITCH_JOY_CON_L:
	case DX_PADTYPE_SWITCH_JOY_CON_R:
		DispStick(ctrl_input.GetLeftX(), ctrl_input.GetLeftY(), 0, 2);
		break;

	default:
		break;
	}
}

// スティックの描画
void ControllerUI::DispStick(short in_x, short in_y, unsigned short offset_x, unsigned short offset_y)
{
	int img_w = 0, img_h = 0;
	GetGraphSize(m_buttonImgHandles[0], &img_w, &img_h);

	float j_mag = (float)m_stickAreaRadius / (float)ANALOG_INPUT_MAX;

	DrawCircle(m_buttonOffsetX[offset_x], m_buttonOffsetY[offset_y], m_stickAreaRadius, GetColor(255, 255, 255), FALSE);
	DrawGraph(m_buttonOffsetX[offset_x] + (in_x * j_mag) - (img_w / 2), m_buttonOffsetY[offset_y] - (in_y * j_mag) - (img_h / 2), m_buttonImgHandles[1], TRUE);
}

// 4ボタンの描画
void ControllerUI::Disp4Button(const ControllerInput& ctrl_input, unsigned short offset_x, unsigned short offset_y)
{
	int img_w = 0, img_h = 0;
	GetGraphSize(m_buttonImgHandles[0], &img_w, &img_h);

	int offset = img_w / 2;

	DrawGraph(m_buttonOffsetX[offset_x] - offset, m_buttonOffsetY[offset_y] - offset - m_buttonAreaRadius, m_buttonImgHandles[ctrl_input.GetNorth()], TRUE);
	DrawGraph(m_buttonOffsetX[offset_x] - offset, m_buttonOffsetY[offset_y] - offset + m_buttonAreaRadius, m_buttonImgHandles[ctrl_input.GetSouth()], TRUE);
	DrawGraph(m_buttonOffsetX[offset_x] - offset - m_buttonAreaRadius, m_buttonOffsetY[offset_y] - offset, m_buttonImgHandles[ctrl_input.GetWest()], TRUE);
	DrawGraph(m_buttonOffsetX[offset_x] - offset + m_buttonAreaRadius, m_buttonOffsetY[offset_y] - offset, m_buttonImgHandles[ctrl_input.GetEast()], TRUE);
}

// 十字キーの描画
void ControllerUI::DispArrow(const ControllerInput& ctrl_input, unsigned short offset_x, unsigned short offset_y)
{
	DrawRotaGraph(m_buttonOffsetX[offset_x], m_buttonOffsetY[offset_y] - m_buttonAreaRadius, 1.0, 0.0, m_arrowImgHandles[ctrl_input.GetArrowUp()], TRUE, FALSE);
	DrawRotaGraph(m_buttonOffsetX[offset_x], m_buttonOffsetY[offset_y] + m_buttonAreaRadius, 1.0, DX_PI, m_arrowImgHandles[ctrl_input.GetArrowDown()], TRUE, FALSE);
	DrawRotaGraph(m_buttonOffsetX[offset_x] - m_buttonAreaRadius, m_buttonOffsetY[offset_y], 1.0, DX_PI / -2.0, m_arrowImgHandles[ctrl_input.GetArrowLeft()], TRUE, FALSE);
	DrawRotaGraph(m_buttonOffsetX[offset_x] + m_buttonAreaRadius, m_buttonOffsetY[offset_y], 1.0, DX_PI / 2.0, m_arrowImgHandles[ctrl_input.GetArrowRight()], TRUE, FALSE);
}

// LRトリガーの描画
void ControllerUI::DispLR(const ControllerInput& ctrl_input)
{
	int img_w = 0, img_h = 0;
	GetGraphSize(m_triggerImgHandles[0], &img_w, &img_h);

	DrawGraph(m_buttonOffsetX[0] - img_w / 2, m_buttonOffsetY[1] - img_h / 2, m_triggerImgHandles[ctrl_input.GetL()], TRUE);
	DrawGraph(m_buttonOffsetX[3] - img_w / 2, m_buttonOffsetY[1] - img_h / 2, m_triggerImgHandles[ctrl_input.GetR()], TRUE);
}

// ZLRトリガーの描画
void ControllerUI::DispZLR(const ControllerInput& ctrl_input)
{
	DrawRotaGraph(m_buttonOffsetX[0], m_buttonOffsetY[0], 1.0, DX_PI, m_triggerImgHandles[ctrl_input.GetZL()], TRUE, FALSE);
	DrawRotaGraph(m_buttonOffsetX[3], m_buttonOffsetY[0], 1.0, DX_PI, m_triggerImgHandles[ctrl_input.GetZR()], TRUE, FALSE);
}
