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
	FighterMotor(Actor* owner, FighterMoveParameters move_params);

	// デストラクタ
	~FighterMotor(){}

	// 更新
	void Update() override;

	// 初期化(復活時用)
	void InitMotor();

	// パラメータの取得
	FighterMoveParameters* GetParameters();

	// マニュアル飛行
	VECTOR ManualFlight(float input_x, float input_y);

	// 機体姿勢をニュートラルに戻す
	bool ReturnNeutral();

	// ピッチ方向にターン
	bool PitchTurn(short turn_direction);

	// ロール方向にターン
	bool RollTurn();

	// きりもみ回転の角度まで傾く
	bool SpinningDiveToLean(short spin_direction);

	// ピッチ方向にスピン
	void PitchDownSpin();

	// きりもみ終了後の姿勢を整える
	bool SpinningDiveAdjust(short spin_direction);

	// 目標速度設定
	void SetTargetSpeed(float target);

	// 目標速度をデフォルトに設定
	void SetTargetSpeedDefault();

	// 目標速度を最高速度に設定
	void SetTargetSpeedMax();

	// 目標速度を最低速度に設定
	void SetTargetSpeedMin();

	// 速度の取得
	float GetSpeed() const;

	// 姿勢判定用の内積値を設定
	// 初期設定用
	void SetPastTurnDot(float value);

	// ターンの進行値を取得
	float GetCurrentTurnValue() const;

private:
	// 自機の移動パラメータ群
	FighterMoveParameters m_moveParams = {};

	// 現在の速度
	float m_speed;

	// ターゲット速度
	float m_targetSpeed;

	// 現状どのくらい傾いているか
	float m_yawSlopeAngle = 0.0f;

	// ターンの進行値(-1.0f ~ 1.0f)
	// ステート毎に値が変わる
	float m_currentTurnValue = 0.0f;

	// 姿勢判定用の内積値を保持する用
	float m_pastTurnDot = 0.0f;

	// 飛行速度の更新
	void UpdateSpeed();

	// 回転のピッチ・ロールをカットする(ヨーのみにして地面と水平にする)
	VECTOR CutPitchRoll(VECTOR rote);
};

#endif