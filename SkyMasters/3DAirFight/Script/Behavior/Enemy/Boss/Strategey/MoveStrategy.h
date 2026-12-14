#pragma once
#include"DxLib.h"
#include <chrono>
#include"../../../../World/WorldSettings.h"
#include"../Boss.h"

enum class StrategyType
{
	CircleMoveStrategy,			// 円形移動
	EllipseMoveStrategy,		// 楕円形移動
	FigureEightMoveStrategy,	// 八の字移動
};

enum class Direction   // 回転方向
{
	Right = 1,		   // 右回転
	Left = -1,		   // 左回転
};

class MoveStrategy
{
public:
	MoveStrategy(Boss* boss);

	virtual ~MoveStrategy(){}

	virtual void Initialize() {};

	virtual void Execute() {};

	virtual void Terminate() {};

	// 軌道上で指定座標に最も近い位置を取得
	VECTOR GetClosestPosition(VECTOR targetPosition);

	// 軌道上の座標を取得（派生クラスで実装）
	virtual VECTOR GetPositionOnPath(float angle) = 0;

	// 速度をセット
	void SetSpeed(float speed);

	// 角度をセット
	void SetAngle(float angle);

	// 回転方向を変更
	void ChangeDirection();

protected:
	// ボス
	Boss* p_boss;

	// 速度
	float m_speed = 1;

	// 角度
	float m_angle = 0;

	// 半径
	float m_radius = 3000.0f;

	// 各運動の原点
	float m_centerX = 0.0f;
	float m_centerY = WorldSettings::FloorHeight+150.0f;
	float m_centerZ = 0.0f;

	// 現在の時刻
	std::chrono::steady_clock::time_point m_previousTime;

	// 回転の向き
	Direction m_direction = Direction::Right;
};