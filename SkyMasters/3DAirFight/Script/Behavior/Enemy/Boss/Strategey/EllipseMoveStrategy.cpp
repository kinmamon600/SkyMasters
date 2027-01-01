#include <chrono>
#include <cmath>
#include "DxLib.h"

#include "EllipseMoveStrategy.h"
#include "Component/Transform.h"
#include "Actor/Actor.h"
#include "../Boss.h"
#include "MoveStrategy.h"

// 初期化
void EllipseMoveStrategy::Initialize()
{

}

// 更新
void EllipseMoveStrategy::Execute()
{
	auto currentTime = std::chrono::high_resolution_clock::now();
	float deltaTime = std::chrono::duration<float>(currentTime - m_previousTime).count();
	m_previousTime = currentTime;

	// 角度の更新
	m_angle += m_speed * static_cast<float>(m_direction) * deltaTime;

	// 座標の計算
	float x = m_centerX + m_radiusX * cosf(m_angle);
	float z = m_centerZ + m_radiusZ * sinf(m_angle);

	// 進行方向を計算
	float dirX = -sinf(m_angle) * static_cast<float>(m_direction);
	float dirZ = cosf(m_angle) * static_cast<float>(m_direction);

	// 進行方向からY軸の回転角を計算
	float rotationY = atan2f(dirX, dirZ);

	// 進行方向と機体の向きを合わせるため角度調整
	rotationY += 135.0f;

	// ボスのTransformを更新
	Transform* tr = p_boss->GetOwner()->GetComponent<Transform>();
	VECTOR pos = tr->GetPosition();
	m_centerY = pos.y;
	tr->SetPosition(VGet(x, m_centerY, z));			   // 座標
	tr->SetRotation(VGet(0.0f, rotationY, 0.0f));      // 回転
}

// 終了
void EllipseMoveStrategy::Terminate()
{

}

// 軌道上の座標を取得
VECTOR EllipseMoveStrategy::GetPositionOnPath(float angle)
{
	return VGet(
		m_centerX + m_radius * cosf(angle),
		m_centerY,
		m_centerZ + m_radius * sinf(angle)
	);
}