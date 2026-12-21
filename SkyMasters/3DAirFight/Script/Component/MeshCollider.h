#ifndef _MESHCOLLIDER_H
#define _MESHCOLLIDER_H

// ライブラリ・ヘッダ
#include "PhysicsCollider.h"
#include "SuperDxPhysics.h"

/// <summary>
/// メッシュコライダー
/// コンポーネントを継承したPhysicsColliderの派生クラス
/// 当たり判定・押し出しはできるが物理的な挙動はできない
/// </summary>
class MeshCollider : public PhysicsCollider
{
public:
	// コンストラクタ
	MeshCollider(Actor* owner, const VECTOR& pos, SDP::MeshDatas* datas);

	// デストラクタ
	~MeshCollider() {};

private:

};

#endif