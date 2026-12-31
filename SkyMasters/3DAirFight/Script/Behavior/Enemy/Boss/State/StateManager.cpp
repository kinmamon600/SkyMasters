#include "StateManager.h"
#include "MoveState.h"
#include "WarpState.h"
#include "StanState.h"
#include "StanWarpState.h"
#include "../Boss.h"

StateManager::StateManager(Boss* boss) :p_boss(boss)
{
	p_currentState = std::make_unique<MoveState>(this, p_boss->GetStrategyManager());
	p_currentState->Initialize();
}

void StateManager::Update()
{
	p_currentState->Execute();

	if (m_stateChangeRequest)
	{
		m_stateChangeRequest = false;
		ChangeState(m_currentStateType);
	}
}

// ステートの変更
void StateManager::ChangeState(StateType newState)
{
	if (p_currentState)
	{
		// 現在のステートの終了
		p_currentState->Terminate();
	}

	// ステートの切り替え
	switch (newState)
	{
	case StateType::Move:
		p_currentState = std::make_unique<MoveState>(this, p_boss->GetStrategyManager());
		break;
	case StateType::Warp:
		p_currentState = std::make_unique<WarpState>(this, p_boss->GetStrategyManager());
		break;
	case StateType::Stan:
		p_currentState = std::make_unique<StanState>(this);
		break;
	case StateType::StanWarp:
		p_currentState = std::make_unique<StanWarpState>(this);
		break;
	case StateType::Dead:
		break;
	}

	if (p_currentState)
	{
		// 現在のステートの初期化
		p_currentState->Initialize();
	}
}

// ボスの取得
Boss* StateManager::GetBoss() const
{
	return p_boss;
}

// ステートの変更を要請
void StateManager::StateChangeRequest(StateType newState)
{
	// 既に遷移要求がある場合
	if (m_stateChangeRequest)
	{
		// スタン要求が優先
		if (newState == StateType::Stan)
		{
			m_currentStateType = newState;
		}

		return;
	}

	m_currentStateType = newState;
	m_stateChangeRequest = true;
}