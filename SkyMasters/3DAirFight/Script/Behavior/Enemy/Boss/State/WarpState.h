#pragma once
#include<vector>
#include "DxLib.h"

#include"StateBase.h"

class Boss;
class StateManager;
class MoveStrategyManager;
class Actor;

class WarpState : public StateBase
{
public:
	WarpState(StateManager* state, MoveStrategyManager* strategy);

	~WarpState(){}

	// 初期化
	void Initialize()override;

	// 更新
	void Execute()override;

	// 終了
	void Terminate()override;
private:
	// ストラテジー管理クラス
	MoveStrategyManager* p_strategyManager;

	std::vector<Actor*> p_fighter;

	VECTOR m_warpPoint = VGet(0.0f,0.0f,0.0f);
};