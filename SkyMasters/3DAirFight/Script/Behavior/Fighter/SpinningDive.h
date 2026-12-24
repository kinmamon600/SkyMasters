#ifndef _SPINNINGDIVE_H
#define _SPINNINGDIVE_H

// ライブラリ・ヘッダ
#include "FighterController.h"

/// <summary>
/// 自機のきりもみ制御クラス
/// </summary>
class SpinningDive : public FighterController
{
public:
	// コンストラクタ
	SpinningDive(){}

	// デストラクタ
	~SpinningDive(){}

	// きりもみのステップ
	enum class SpinningDiveStep
	{
		SetUp,
		ToLean,
		Spin,
		Adjust,
	};

	// 処理の開始
	void Enter(Actor* p_fighter, Actor* p_camera) override;

	// 更新
	void Update(Actor* p_fighter, Actor* p_camera) override;

	// 処理の終了
	void Exit(Actor* p_fighter, Actor* p_camera) override;

private:
	// ステップ
	SpinningDiveStep m_step = SpinningDiveStep::SetUp;

	// カメラの座標補正値Y
	float m_cameraCorrectionY = 0.0f;
};

#endif