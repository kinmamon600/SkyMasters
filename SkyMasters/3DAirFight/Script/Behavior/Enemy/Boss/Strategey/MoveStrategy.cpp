#include"MoveStrategy.h"

MoveStrategy::MoveStrategy(Boss* boss) :p_boss(boss) 
{
	m_previousTime = std::chrono::steady_clock::now();
}

// 速度をセット
void MoveStrategy::SetSpeed(float speed)
{
	m_speed = speed;
}

// 角度をセット
void MoveStrategy::SetAngle(float angle)
{
	m_angle = angle;
}

// 回転方向を変更
void MoveStrategy::ChangeDirection()
{
	if (m_direction == Direction::Right)
	{
		m_direction = Direction::Left;
	}
	else
	{
		m_direction = Direction::Right;
	}
}