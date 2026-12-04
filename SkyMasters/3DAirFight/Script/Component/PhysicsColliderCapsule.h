#ifndef _PHYSICSCOLLIDERCAPSULE_H
#define _PHYSICSCOLLIDERCAPSULE_H

// ライブラリ・ヘッダ
#include "PhysicsCollider.h"
#include "SuperDxPhysics.h"

/// <summary>
/// 物理コライダー[カプセル]
/// コンポーネントを継承したPhysicsColliderの派生クラス
/// </summary>
class PhysicsColliderCapsule : public PhysicsCollider
{
public:
	// コンストラクタ
	PhysicsColliderCapsule(Actor* owner, const VECTOR& pos, float length, float radius, PhysicsCollider::MotionType type, float mass);

	// デストラクタ
	~PhysicsColliderCapsule() {};

private:

};

#endif