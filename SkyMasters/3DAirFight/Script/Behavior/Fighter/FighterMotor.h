#ifndef _FIGHTERMOTOR_H
#define _FIGHTERMOTOR_H

// ライブラリ・ヘッダ
#include "Behavior/MonoBehavior.h"
#include "FighterParameters.h"

/// <summary>
/// 自機を実際に制御するクラス
/// </summary>
class FighterMotor : public MonoBehavior
{
public:
	// コンストラクタ
	FighterMotor(Actor* owner, FighterMoveParameters move_params) : MonoBehavior(owner), m_moveParams(move_params){}

	// デストラクタ
	~FighterMotor(){}

	// マニュアル飛行
	void ManualFlight();

	// 機体姿勢をニュートラルに戻す
	bool ReturnNeutral();

private:
	// 自機の移動パラメータ群
	FighterMoveParameters m_moveParams = {};

	// ターンの進行値(-1.0f ~ 1.0f)
	// ステート毎に値が変わる
	float m_currentTurnValue = 0.0f;

	// 姿勢判定用の内積値を保持する用
	float m_pastTurnDot = 0.0f;

	// 回転のピッチ・ロールをカットする(ヨーのみにして地面と水平にする)
	VECTOR CutPitchRoll(VECTOR rote);
};

#endif