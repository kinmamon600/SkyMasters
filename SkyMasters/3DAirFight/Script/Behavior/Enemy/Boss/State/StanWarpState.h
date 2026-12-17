#pragma once
#include"StateBase.h"
#include"StateManager.h"

class StanWarpState : public StateBase
{
public:
	StanWarpState(StateManager* state) :StateBase(state) {}

	~StanWarpState()override{}

	// 初期化
	void Initialize()override {}

	// 更新
	void Execute()override {}

	// 終了
	void Terminate()override {}
};