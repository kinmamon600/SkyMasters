#include<cmath>
#include <chrono>
#include <DxLib.h>

#include "CircleMoveStrategy.h"
#include "MoveStrategy.h"
#include "../Boss.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"

// 初期化
void CircleMoveStrategy::Initialize()
{

}

// 更新
void CircleMoveStrategy::Execute()
{
	auto currentTime = std::chrono::high_resolution_clock::now();
	float deltaTime = std::chrono::duration<float>(currentTime - m_previousTime).count();
	m_previousTime = currentTime;

	// 角度の更新
	m_angle += m_speed * static_cast<float>(m_direction) * deltaTime;

	// 座標の計算
	float x = m_centerX + m_radius * cosf(m_angle);
	float z = m_centerZ + m_radius * sinf(m_angle);

	// 進行方向を計算
	float dirX = -sinf(m_angle) * static_cast<float>(m_direction);
	float dirZ = cosf(m_angle) * static_cast<float>(m_direction);

	// 進行方向からY軸の回転角を計算
	float rotationY = atan2f(dirX, dirZ);

	// 進行方向と機体の向きを合わせるため角度調整
	rotationY += 135.0f;

	// ラジアンから度数法に変換
	rotationY = rotationY * 180.0f / DX_PI;

	// ボスのTransformを更新
	Transform* tr = p_boss->GetOwner()->GetComponent<Transform>();
	VECTOR pos = tr->GetPosition();
	m_centerY = pos.y;
	tr->SetPosition(VGet(x, m_centerY, z));			   // 座標
	tr->SetRotation(VGet(0.0f, rotationY, 0.0f));      // 回転
}

// 終了
void CircleMoveStrategy::Terminate()
{

}

// 軌道上の座標を取得
VECTOR CircleMoveStrategy::GetPositionOnPath(float angle)
{
	return VGet(
		m_centerX + m_radius * cosf(angle),
		m_centerY,
		m_centerZ + m_radius * sinf(angle)
	);
}