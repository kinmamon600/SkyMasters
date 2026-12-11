#pragma once
#include"../EnemyBase.h"

class Boss : public EnemyBase
{
public:
	Boss(Actor* owner,int hp,int atk):EnemyBase(owner, hp, atk) {}

	// デストラクタ
	~Boss()override{}

	// 更新処理
	void Update()override;

	// コライダーがアタッチされている時、接触時に呼ばれる
	void IsContact(Actor* other) override;

	short GetArmor();
	void SetArmor(short num);

private:
	// アーマーの数
	short m_armor = 3;
};
