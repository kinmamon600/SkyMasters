// ライブラリ・ヘッダ
#include "MeshCollider.h"
#include "SuperDxPhysics.h"

// コンストラクタ
MeshCollider::MeshCollider(Actor* owner, const VECTOR& pos, SDP::MeshDatas* datas)
	: PhysicsCollider(owner)
{
	m_sdpID = SDP::CreatePhysicalLargeTriMesh(pos, datas, ePfxMotionType::kPfxMotionTypeFixed, 1.0f, m_colliderColor);
	SDP::SetMassInv(m_sdpID, 0.0f);	// 逆質量0で無限大の質量に設定
	SetTransform();
}
