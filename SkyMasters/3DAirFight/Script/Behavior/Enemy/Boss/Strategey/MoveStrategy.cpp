#include"MoveStrategy.h"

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