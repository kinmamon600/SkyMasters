#pragma once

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
	MoveStrategy(){}

	virtual ~MoveStrategy(){}

	virtual void Initialize() {};

	virtual void Execute() {};

	virtual StrategyType Terminate() {};

	// 回転方向を変更
	void ChangeDirection();

protected:
	float m_speed = 1;

	// 回転の向き
	Direction m_direction = Direction::Right;
};