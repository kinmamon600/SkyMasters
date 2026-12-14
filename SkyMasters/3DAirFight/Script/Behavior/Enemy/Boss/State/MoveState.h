#pragma once
#include"StateBase.h"
#include"../Strategey/MoveStrategyManager.h"

class MoveState : public StateBase
{
public:
	MoveState(MoveStrategyManager* sm) { p_strategyManager = sm; }

	~MoveState()override{}

	// 初期化
	void Initialize()override{}

	// 更新
	void Execute()override{}

	// 終了
	void Terminate()override{}
private:
	// ストラテジー管理クラス
	MoveStrategyManager* p_strategyManager;
};