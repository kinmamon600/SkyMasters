#pragma once
#include"StateBase.h"

class MoveState : public StateBase
{
public:
	MoveState(){}

	~MoveState()override{}

	// 初期化
	void Initialize()override{}

	// 更新
	void Execute()override{}

	// 終了
	StateType Terminate()override{}
};