// ライブラリ・ヘッダ
#include "MonoBehavior.h"
#include "SuperDxPhysics.h"
#include "../Component/PhysicsCollider.h"
#include "../Game/Game.h"
#include "Actor/Actor.h"
#include "../Game/ObserverManager/ObserverManager.h"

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
void MonoBehavior::CheckContact(std::vector<Component*>& p_physicsColliders)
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
			for (auto comp : p_physicsColliders)
			{
				PhysicsCollider* pc = comp->GetOwner()->GetComponent<PhysicsCollider>();

				if (pc == nullptr) { continue; }

				if (pc->GetID() == id_b)
				{
					IsContact(comp->GetOwner());
				}
			}
		}

		if (id_b == my_id)
		{
			for (auto comp : p_physicsColliders)
			{
				PhysicsCollider* pc = comp->GetOwner()->GetComponent<PhysicsCollider>();

				if (pc == nullptr) { continue; }

				if (pc->GetID() == id_a)
				{
					IsContact(comp->GetOwner());
				}
			}
		}
	}
}

// 通知を送信する
void MonoBehavior::Notify(EventList event)
{
	m_owner->GetGame()->GetObserverManager()->Notify(event);
}
