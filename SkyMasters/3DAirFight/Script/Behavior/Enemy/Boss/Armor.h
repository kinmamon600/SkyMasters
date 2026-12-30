#pragma once


#include "../EnemyBase.h"

class Boss;

class Armor : public EnemyBase
{
public:
	Armor(Actor* owner, int hp, int atk, Boss* boss) :EnemyBase(owner, hp, atk), p_boss(boss) {}

	~Armor()override{}

	// 更新処理
	void Update()override;

	// コライダーがアタッチされている時、接触時に呼ばれる
	void IsContact(Actor* other) override;

private:
	Boss* p_boss;

	// 死亡処理
	void Die();
};