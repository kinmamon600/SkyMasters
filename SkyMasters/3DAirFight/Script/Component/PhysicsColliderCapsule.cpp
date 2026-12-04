// ライブラリ・ヘッダ
#include "PhysicsColliderCapsule.h"
#include "SuperDxPhysics.h"

// コンストラクタ
PhysicsColliderCapsule::PhysicsColliderCapsule(Actor* owner, const VECTOR& pos, float length, float radius, PhysicsCollider::MotionType type, float mass)
	: PhysicsCollider(owner)
{
	m_sdpID = SDP::CreatePhysicalCylinder(pos, length, radius, static_cast<ePfxMotionType>(type), mass, m_colliderColor);
	SetTransform();
}
