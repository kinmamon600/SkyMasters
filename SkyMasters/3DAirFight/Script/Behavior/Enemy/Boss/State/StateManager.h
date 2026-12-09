#pragma once
#include"StateBase.h"
#include"../Boss.h"

#include <memory>

/// <summary>
/// ステートを管理する
/// </summary>
class StateManager
{
public:
	StateManager(Boss* boss);

	~StateManager() {};

	void Update();

	// ゲームの取得
	Boss* GetBoss() const;

	// ステートの変更を要請
	void StateChangeRequest(StateType newState);

private:
	// ゲーム
	Boss* p_boss;

	// 現在のステート
	std::unique_ptr<StateBase> p_currentState = nullptr;

	bool m_stateChangeRequest = false;

	// 現在のステートタイプ
	StateType m_currentStateType = StateType::Move;

	// ステートの変更
	void ChangeState(StateType newState);
};