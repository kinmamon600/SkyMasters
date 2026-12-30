#include "Boss.h"
#include "Actor/Actor.h"
#include "Behavior/Bullet.h"

Boss::Boss(Actor* owner, int hp, int atk, std::vector<Actor*> fighter) 
	:EnemyBase(owner, hp, atk), p_fighter(fighter)
{
	m_previousTime = std::chrono::steady_clock::now();

	p_strategyManager = new MoveStrategyManager(this);
	p_stateManager = new StateManager(this);
}

void Boss::Update()
{
	auto currentTime = std::chrono::high_resolution_clock::now();
	m_deltaTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - m_previousTime).count();
	m_previousTime = currentTime;


	p_stateManager->Update();
}

// コライダーがアタッチされている時、接触時に呼ばれる
void Boss::IsContact(Actor* other)
{
	if (other->GetLayer() == ActorLayer::PlayerBullet)
	{
		if (m_canDamage)
		{
			// 敵弾に当たったらダメージ
			Bullet* bullet = other->GetComponent<Bullet>();
			if (bullet == nullptr) { return; }

			m_hp -= bullet->GetDamage();

			// ヒットポイントが0になったら死亡処理
			if (m_hp < 1)
			{
				p_stateManager->StateChangeRequest(StateType::Dead);
			}
		}
	}
}

// HPを減らす
void Boss::HitHp(short num)
{
	m_hp -= num;
}

short Boss::GetArmor() const
{
	return m_armor;
}

void Boss::SetArmor()
{
	m_armor -= m_armor;
}

// 被ダメ可能フラグ切り替え
void Boss::CanDamage(bool flag)
{
	m_canDamage = flag;
}

// ステート管理クラスのゲッター
StateManager* Boss::GetStateManager()
{
	return p_stateManager;
}

// ストラテジー管理クラスのゲッター
MoveStrategyManager* Boss::GetStrategyManager()
{
	return p_strategyManager;
}