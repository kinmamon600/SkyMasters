#pragma once
#include<memory>

#include"MoveStrategy.h"
#include"../Boss.h"

class MoveStrategyManager
{
public:
	MoveStrategyManager(Boss* boss);

	~MoveStrategyManager(){}

	void Update();

	// ゲームの取得
	Boss* GetBoss() const;

	// ストラテジーの変更を要請
	void StrategyChangeRequest(StrategyType newStrategy);

private:
	Boss* p_boss;

	// 現在のストラテジー
	std::unique_ptr<MoveStrategy> p_currentStrategy = nullptr;

	// 現在のストラテジータイプ
	StrategyType m_currentStrategyType = StrategyType::CircleMoveStrategy;

	bool m_strategyChangeRequest = false;

	// ストラテジーの変更
	void ChangeStrategy(StrategyType newStrategy);
};