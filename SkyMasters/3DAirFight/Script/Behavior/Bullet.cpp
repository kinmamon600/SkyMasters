// ライブラリ・ヘッダ
#include <cmath>
#include "Bullet.h"
#include "../World/WorldSettings.h"
#include "../Component/Transform.h"
#include "../Screen/Screen.h"
#include "../Actor/Actor.h"
#include "../Component/PhysicsColliderSphere.h"
#include "../Component/PhysicsColliderCylinder.h"
#include "../Game/Game.h"
#include "../Game/ObserverManager/EventList.h"

// コンストラクタ
Bullet::Bullet(Actor* owner, BulletParameters params)
	: MonoBehavior(owner), m_params(params)
{
	// パラメータ設定
	m_params.velocity = VScale(m_params.velocity, 1.0f / Screen::FPS);
	m_params.acceleration = m_params.acceleration / Screen::FPS;

	// コライダーのアタッチと設定
	new PhysicsColliderSphere(owner, VGet(0.0f, 0.0f, 0.0f), 3.0f, PhysicsCollider::Trigger, 1.0f);
	//new PhysicsColliderCylinder(owner, VGet(0.0f, 0.0f, 0.0f), 10.0f, 1.2f, PhysicsCollider::Trigger, 1.0f);
}

// 更新
void Bullet::Update()
{
	UpdateVelocity();

	Transform* tr = m_owner->GetComponent<Transform>();

	VECTOR pos = tr->GetPosition();

	float xz_size = std::sqrt(pos.x * pos.x + pos.z * pos.z);

	if (xz_size >= WorldSettings::WorldRadius)
	{
		m_owner->SetState(Actor::EDead);
	}

	if (abs(pos.y) >= WorldSettings::WorldLength)
	{
		m_owner->SetState(Actor::EDead);
	}

	if (m_params.acceleration > 0.0f && VSize(m_params.velocity) < m_params.maxSpeed)
	{
		VECTOR vec = VScale(VNorm(m_params.velocity), m_params.acceleration);
		m_params.velocity = VAdd(m_params.velocity, vec);
	}

	tr->SetPosition(VAdd(pos, m_params.velocity));
}

// 当たり判定
void Bullet::IsContact(Actor* other)
{
	// 地形に当たったら消去
	if (other->GetLayer() == ActorLayer::Terrain)
	{
		m_owner->SetState(Actor::EDead);
	}
}

// パラメータの取得
BulletParameters Bullet::GetParams() const
{
	return m_params;
}

// ダメージの取得
float Bullet::GetDamage() const
{
	return m_params.damage;
}
