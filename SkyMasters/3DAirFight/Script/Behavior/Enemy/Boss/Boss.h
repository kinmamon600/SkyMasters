#pragma once
#include<vector>
#include "../EnemyBase.h"
#include "State/StateManager.h"
#include "Strategey/MoveStrategyManager.h"

class Actor;

class Boss : public EnemyBase
{
public:
	Boss(Actor* owner, int hp, int atk, std::vector<Actor*> fighter);

	// デストラクタ
	~Boss()override{}

	// 更新処理
	void Update()override;

	// コライダーがアタッチされている時、接触時に呼ばれる
	void IsContact(Actor* other) override;

	// HPを減らす
	void HitHp(short num);

	short GetArmor()const;
	void SetArmor();

	// 被ダメ可能フラグ切り替え
	void CanDamage(bool flag);

	// ステート管理クラスのゲッター
	StateManager* GetStateManager();

	// ストラテジー管理クラスのゲッター
	MoveStrategyManager* GetStrategyManager();

	std::vector<Actor*> p_fighter;
private:
	// アーマーの数
	short m_armor = 3;

	// 被ダメ可能フラグ
	bool m_canDamage = false;

	// ステート管理クラス
	StateManager* p_stateManager;

	// ストラテジー管理クラス
	MoveStrategyManager* p_strategyManager;

	// 現在の時刻
	std::chrono::steady_clock::time_point m_previousTime;
	float m_deltaTime = 0;
};