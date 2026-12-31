// ライブラリ・ヘッダ
#include "PhysicsCollider.h"
#include "SuperDxPhysics.h"
#include "Actor/Actor.h"
#include "ComponentUpdateOrder.h"
#include "Transform.h"

// コンストラクタ
PhysicsCollider::PhysicsCollider(Actor* owner)
	:Component(owner, static_cast<int>(ComponentUpdateOrder::PhysicsCollider))
{

}

// デストラクタ
PhysicsCollider::~PhysicsCollider()
{
	SDP::DestroyPhysicalObject(m_sdpID);
}

// 更新処理
void PhysicsCollider::Update()
{
	// 自身がアタッチされているアクターのトランスフォームを取得
	Transform* owner_tr = m_owner->GetComponent<Transform>();

	// トランスフォームを更新
	if (owner_tr != nullptr)
	{
		MATRIX mat = SDP::GetMatrix(m_sdpID);

		float rotX = 0.0f, rotY = 0.0f, rotZ = 0.0f;

		GetMatrixXYZRotation(&mat, &rotX, &rotY, &rotZ);
		rotX = (rotX * 180.0f) / DX_PI;
		rotY = (rotY * 180.0f) / DX_PI;
		rotZ = (rotZ * 180.0f) / DX_PI;

		VECTOR pos = VAdd(VGet(mat.m[3][0], mat.m[3][1], mat.m[3][2]), VScale(m_colliderOffset, -1.0f));
		VECTOR rote = VAdd(VGet(rotX, rotY, rotZ), VScale(m_colliderRotate, -1.0f));

		owner_tr->SetPosition(pos);
		owner_tr->SetRotation(rote);
	}
}

// 座標取得
VECTOR PhysicsCollider::GetPosition()
{
	VECTOR pos = VAdd(SDP::GetPosition(m_sdpID), VScale(m_colliderOffset, -1.0f));
	return pos;
}

// 回転取得
VECTOR PhysicsCollider::GetRotate()
{
	VECTOR rote = VAdd(SDP::GetRotate(m_sdpID), VScale(m_colliderRotate, -1.0f));
	return rote;
}

// 向き取得
VECTOR PhysicsCollider::GetDirection(const VECTOR& std_vec)
{
	return SDP::GetDirection(m_sdpID, std_vec);
}

// 速度設定
void PhysicsCollider::SetLinerVelocity(const VECTOR& vec)
{
	SDP::SetLinerVelocity(m_sdpID, vec);
}

// 角速度設定
void PhysicsCollider::SetAngularVelocity(const VECTOR& vec)
{
	SDP::SetAngularVelocity(m_sdpID, vec);
}

// 回転移動
float PhysicsCollider::MoveRotate(const VECTOR& rote, float time_step)
{
	return SDP::MoveRotate(m_sdpID, rote, time_step);
}

// 速度取得
VECTOR PhysicsCollider::GetLinerVelocity()
{
	return SDP::GetLinerVelocity(m_sdpID);
}

VECTOR PhysicsCollider::GetAngularVelocity()
{
	return SDP::GetAngularVelocity(m_sdpID);
}

// 質量・逆質量設定
void PhysicsCollider::SetMass(float mass)
{
	SDP::SetMass(m_sdpID, mass);
}

void PhysicsCollider::SetMassInv(float inv_mass)
{
	SDP::SetMassInv(m_sdpID, inv_mass);
}

// 質量・逆質量取得
float PhysicsCollider::GetMass()
{
	return SDP::GetMass(m_sdpID);
}

float PhysicsCollider::GetMassInv()
{
	return SDP::GetMassInv(m_sdpID);
}

// 摩擦設定
void PhysicsCollider::SetFriction(float fric)
{
	SDP::SetFriction(m_sdpID, fric);
}

// 摩擦取得
float PhysicsCollider::GetFriction()
{
	return SDP::GetFriction(m_sdpID);
}

// 反発係数設定
void PhysicsCollider::SetRestitution(float elastic)
{
	SDP::SetRestitution(m_sdpID, elastic);
}

// 反発係数取得
float PhysicsCollider::GetRestitution()
{
	return SDP::GetRestitution(m_sdpID);
}

// SDP上のオブジェクトIDの取得
int PhysicsCollider::GetID() const
{
	return m_sdpID;
}

// 当たり判定のオフセット設定
void PhysicsCollider::SetColliderOffset(const VECTOR& offset)
{
	m_colliderOffset = offset;
	VECTOR pos = SDP::GetPosition(m_sdpID);
	pos = VAdd(pos, m_colliderOffset);
	SDP::SetPosition(m_sdpID, pos);
}

// 当たり判定のオフセット取得
VECTOR PhysicsCollider::GetColliderOffset()
{
	return m_colliderOffset;
}

// 当たり判定の回転設定
void PhysicsCollider::SetColliderRotate(const VECTOR& rotate)
{
	m_colliderRotate = rotate;
	VECTOR rote = SDP::GetRotate(m_sdpID);
	rote = VAdd(rote, m_colliderRotate);
	SDP::SetRotate(m_sdpID, rote);
}

// 当たり判定の回転取得
VECTOR PhysicsCollider::GetColliderRotate()
{
	return m_colliderRotate;
}

// 重力加速度の取得
float PhysicsCollider::GetGravityScale()
{
	return SDP::GetGravity();
}

// トランスフォームの設定(初期設定用)
void PhysicsCollider::SetTransform()
{
	// トランスフォームの取得
	Transform* tr = m_owner->GetComponent<Transform>();
	if (tr == nullptr) { return; }

	// SDPの座標・回転設定
	SDP::SetPosition(m_sdpID, tr->GetPosition());
	SDP::SetRotate(m_sdpID, tr->GetRotation());
}
