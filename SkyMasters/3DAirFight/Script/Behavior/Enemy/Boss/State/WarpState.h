#pragma once
#include"StateBase.h"
#include"../Strategey/MoveStrategyManager.h"
#include"StateManager.h"
#include"Actor/Actor.h"

class WarpState : public StateBase
{
public:
	WarpState(StateManager* state) :StateBase(state){ p_fighter = p_strategyManager->GetBoss()->p_fighter; }

	~WarpState(){}

	// 初期化
	void Initialize()override {}

	// 更新
	void Execute()override {}

	// 終了
	void Terminate()override {}
private:
	// ステート管理クラス
	StateManager* p_stateManager;

	// ストラテジー管理クラス
	MoveStrategyManager* p_strategyManager;

	std::vector<Actor*> p_fighter;

	VECTOR m_warpPoint;
};