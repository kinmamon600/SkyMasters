#include<cfloat>

#include "MoveStrategy.h"

MoveStrategy::MoveStrategy(Boss* boss) :p_boss(boss) 
{
	m_previousTime = std::chrono::steady_clock::now();
}

// 軌道上で指定座標に最も近い位置を取得
VECTOR MoveStrategy::GetClosestPosition(VECTOR targetPosition)
{
    VECTOR closestPosition = VGet(0, 0, 0);
    float minDistance = FLT_MAX;

    // 軌道を360分割して探索
    for (int i = 0; i < 360; i++)
    {
        float angle = DX_PI_F * 2.0f * i / 360.0f;

        // 軌道上の座標を取得
        VECTOR position = GetPositionOnPath(angle);

        // 指定座標との距離を計算
        float distance = VSize(
            VSub(targetPosition, position)
        );

        // 最短距離なら更新
        if (distance < minDistance)
        {
            minDistance = distance;
            closestPosition = position;
        }
    }

    return closestPosition;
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