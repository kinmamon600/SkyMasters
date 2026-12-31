#pragma once
#include<chrono>

#include"StateBase.h"


class StanState : public StateBase
{
public:
	StanState(StateManager* state):StateBase(state){}

	~StanState()override{}

	// 初期化
	void Initialize()override;

	// 更新
	void Execute()override;

	// 終了
	void Terminate()override;
private:
	// 現在の時刻
	std::chrono::steady_clock::time_point m_previousTime;
	float m_deltaTime = 0;
};