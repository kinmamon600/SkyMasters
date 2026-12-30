#pragma once
#include<chrono>

#include"StateBase.h"

class MoveStrategyManager;

class MoveState : public StateBase
{
public:
	MoveState(StateManager* state,MoveStrategyManager* strategy) 
		:StateBase(state)
	{
		p_strategyManager = strategy; 
	}

	~MoveState()override{}

	// 初期化
	void Initialize()override;

	// 更新
	void Execute()override;

	// 終了
	void Terminate()override;
private:
	// ストラテジー管理クラス
	MoveStrategyManager* p_strategyManager;

	// 現在の時刻
	std::chrono::steady_clock::time_point m_previousTime;
	float m_deltaTime = 0;

	// 確率でステート変更
	void Lottery(short pro);
};