#pragma once
#include"../EnemyBase.h"
#include"Actor/Actor.h"
#include"State/StateManager.h"
#include"Strategey/MoveStrategyManager.h"

class Boss : public EnemyBase
{
public:
	Boss(Actor* owner,int hp,int atk,std::vector<Actor*> fighter):EnemyBase(owner, hp, atk) 
	{
		p_fighter = fighter;

		m_previousTime = std::chrono::steady_clock::now();
	}

	// デストラクタ
	~Boss()override{}

	// 更新処理
	void Update()override;

	// コライダーがアタッチされている時、接触時に呼ばれる
	void IsContact(Actor* other) override;

	short GetArmor();
	void SetArmor(short num);

	// 確率でステート変更
	StateType Lottery(short pro, StateType type);

	std::vector<Actor*> p_fighter;
private:
	// アーマーの数
	short m_armor = 3;

	// ワープフラグ
	bool m_canWarp = true;

	// ステート管理クラス
	StateManager* p_stateManager;

	// ストラテジー管理クラス
	MoveStrategyManager* p_strategyManager;

	// 現在の時刻
	std::chrono::steady_clock::time_point m_previousTime;
	float m_deltaTime = 0;
};