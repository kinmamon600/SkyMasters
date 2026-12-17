#pragma once
#include"StateBase.h"

class StanState : public StateBase
{
public:
	StanState(StateManager* state):StateBase(state){}

	~StanState()override{}

	// 初期化
	void Initialize()override {}

	// 更新
	void Execute()override {}

	// 終了
	void Terminate()override {}
};