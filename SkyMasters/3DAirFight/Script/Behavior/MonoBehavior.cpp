// ライブラリ・ヘッダ
#include "MonoBehavior.h"
#include "Component/ComponentUpdateOrder.h"
#include "SuperDxPhysics.h"
#include "Component/PhysicsCollider.h"
#include "Game/Game.h"
#include "Actor/Actor.h"
#include "Game/ObserverManager/ObserverManager.h"
#include "Component/ComponentManager.h"

// コンストラクタ
MonoBehavior::MonoBehavior(Actor* owner) : Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour))
{
	m_owner->GetGame()->GetObserverManager()->AddMonoBehavior(this);
}

// デストラクタ
MonoBehavior::~MonoBehavior()
{
	m_owner->GetGame()->GetObserverManager()->RemoveMonoBehavior(this);
}

// コライダーがアタッチされている時、接触を判定する
void MonoBehavior::CheckContact()
{
	// コライダーがアタッチされているか確認
	PhysicsCollider* pc = m_owner->GetComponent<PhysicsCollider>();
	if (pc == nullptr) { return; }

	// IDがあるか確認
	int my_id = pc->GetID();
	if (my_id == SDP::ID_NULL) { return; }

	// 当たり判定を確認
	PfxRigidBodyWorld* rb_world = &physicsGetWorld();

	for (unsigned int i = 0; i < rb_world->getContactCount(); ++i)
	{
		const PfxContactManifold& contact = rb_world->getContactManifold(i);

		if (contact.getNumContacts() <= 0)
		{
			continue;
		}

		int id_a = contact.getRigidBodyIdA();
		int id_b = contact.getRigidBodyIdB();

		if (id_a == my_id)
		{
			PhysicsCollider* pc = m_owner->GetGame()->GetComponentManager()->GetPhysicsColliderByID(id_b);

			if (pc != nullptr)
			{
				IsContact(pc->GetOwner());
				continue;
			}
		}

		if (id_b == my_id)
		{
			PhysicsCollider* pc = m_owner->GetGame()->GetComponentManager()->GetPhysicsColliderByID(id_a);

			if (pc != nullptr)
			{
				IsContact(pc->GetOwner());
				continue;
			}
		}
	}
}

// 通知を送信する
void MonoBehavior::Notify(EventList event)
{
	m_owner->GetGame()->GetObserverManager()->Notify(event);
}

// レイを発射する
Actor* MonoBehavior::RayCast(const VECTOR& start, const VECTOR& direction)
{
	int id = SDP::RayCast(start, direction);

	if (id == -1) { return nullptr; }

	PhysicsCollider* pc = m_owner->GetGame()->GetComponentManager()->GetPhysicsColliderByID(id);

	if (pc == nullptr) { return nullptr; }

	return pc->GetOwner();
}
