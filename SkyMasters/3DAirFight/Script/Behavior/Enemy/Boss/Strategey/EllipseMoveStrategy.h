#pragma once

#include"MoveStrategy.h"
/// <summary>
/// 楕円運動
/// </summary>
class EllipseMoveStrategy : public MoveStrategy
{
public:
	EllipseMoveStrategy(Boss* boss) :MoveStrategy(boss){}

	~EllipseMoveStrategy()override {}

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
	float m_radiusX = 2000.0f;
	float m_radiusZ = m_radius;
};