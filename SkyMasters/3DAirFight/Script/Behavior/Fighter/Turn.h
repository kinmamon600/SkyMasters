#ifndef _TURN_H
#define _TURN_H

// ライブラリ・ヘッダ
#include "FighterController.h"

/// <summary>
/// 自機のオートターン制御クラス
/// </summary>
class Turn : public FighterController
{
public:
	// コンストラクタ
	Turn(){}

	// デストラクタ
	~Turn() {}

	// ターンのステップ
	enum class TurnStep
	{
		SetUp,
		PitchTurn,
		RollTurn,
	};

	// 処理の開始
	void Enter(Actor* p_fighter, Actor* p_camera) override;

	// 更新
	void Update(Actor* p_fighter, Actor* p_camera) override;

	// 処理の終了
	void Exit(Actor* p_fighter, Actor* p_camera) override;

private:
	// ステップ
	TurnStep m_step = TurnStep::SetUp;
};

#endif