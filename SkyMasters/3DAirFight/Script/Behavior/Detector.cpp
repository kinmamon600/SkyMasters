// ライブラリ・ヘッダ
#include "Detector.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"
#include "Component/PhysicsColliderSphere.h"

// コンストラクタ
Detector::Detector(Actor* owner, float radius, ActorLayer target, std::function<void(Actor*)> func, Component* parent)
	: MonoBehavior(owner)
{
	// トランスフォームのアタッチ
	Transform* tr = new Transform(owner);

	// コライダーのアタッチ
	new PhysicsColliderSphere(owner, VGet(0.0f, 0.0f, 0.0f), radius, PhysicsCollider::Trigger, 1.0f);

	// 検知対象の設定
	m_targetLayer = target;

	// 呼び出す関数のポインタ設定
	p_func = func;

	// 自分の親を設定
	m_parent = parent;
}

// 更新
void Detector::Update()
{
	// 自身の座標を親の座標に合わせる
	Transform* parent_tr = m_parent->GetOwner()->GetComponent<Transform>();
	m_owner->GetComponent<Transform>()->SetPosition(parent_tr->GetPosition());
}

// 親アクターの死を伝える
void Detector::KillParent()
{
	m_parent = nullptr;
}

// コライダーがアタッチされている時、接触時に呼ばれる
void Detector::IsContact(Actor* other)
{
	if (m_parent == nullptr)
	{
		m_owner->SetState(Actor::State::EDead);
		return;
	}

	// 指定されたレイヤーと一致したら関数実行
	if (other->GetLayer() == m_targetLayer)
	{
		p_func(other);
	}
}
