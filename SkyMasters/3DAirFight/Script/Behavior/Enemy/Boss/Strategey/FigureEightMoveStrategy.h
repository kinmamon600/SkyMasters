#pragma once

#include"MoveStrategy.h"

/// <summary>
/// 八の字移動
/// </summary>
class FigureEightMoveStrategy : public MoveStrategy
{
public:
	FigureEightMoveStrategy(Boss* boss):MoveStrategy(boss){}

	~FigureEightMoveStrategy()override {}

	// 初期化
	void Initialize() override {};

	// 更新
	void Execute() override {};

	// 終了
	void Terminate() override {};

	// 軌道上の座標を取得
	VECTOR GetPositionOnPath(float angle) override;
private:
	// 半径
	float m_radiusX = m_radius;
	float m_radiusZ = 2000.0f;
};
