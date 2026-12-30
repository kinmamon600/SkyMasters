#pragma once

#include "MoveStrategy.h"

/// <summary>
/// 円運動
/// </summary>
class CircleMoveStrategy : public MoveStrategy
{
public:
	CircleMoveStrategy(Boss* boss) :MoveStrategy(boss) {}

	~CircleMoveStrategy()override{}

	// 初期化
	void Initialize() override;

	// 更新
	void Execute() override;

	// 終了
	void Terminate() override;

	// 軌道上の座標を取得
	VECTOR GetPositionOnPath(float angle) override;
};