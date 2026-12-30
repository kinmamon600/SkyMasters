#include "Armor.h"
#include "Actor/Actor.h"
#include "Behavior/Bullet.h"
#include "Boss.h"

// 更新処理
void Armor::Update()
{

}

// コライダーがアタッチされている時、接触時に呼ばれる
void Armor::IsContact(Actor* other)
{
	if (other->GetLayer() == ActorLayer::PlayerBullet)
	{
		// 敵弾に当たったらダメージ
		Bullet* bullet = other->GetComponent<Bullet>();
		if (bullet == nullptr) { return; }

		m_hp -= bullet->GetDamage();

		// ヒットポイントが0になったら死亡処理
		if (m_hp < 1)
		{
			Die();
			return;
		}
	}
}

void Armor::Die()
{
	// アーマーの数減らす
	p_boss->SetArmor();
	// アーマーが０個ならボスの被ダメ可能フラグ
	if (p_boss->GetArmor() == 0)
	{
		p_boss->CanDamage(true);
	}

	// スタンに移行
	p_boss->GetStateManager()->StateChangeRequest(StateType::Stan);
}