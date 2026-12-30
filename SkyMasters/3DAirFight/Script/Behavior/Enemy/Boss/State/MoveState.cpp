#include <chrono>
#include <memory>
#include "DxLib.h"

#include "MoveState.h"
#include "StateManager.h"
#include "../Strategey/MoveStrategy.h"
#include "../Strategey/MoveStrategyManager.h"

// 初期化
void MoveState::Initialize()
{

}

// 更新
void MoveState::Execute()
{
	// 今の移動法を実行
	p_strategyManager->Update();

	auto currentTime = std::chrono::high_resolution_clock::now();
	m_deltaTime = std::chrono::duration<float>(currentTime - m_previousTime).count();
	m_previousTime = currentTime;

	// 一定時間経過でワープの抽選
	if (m_deltaTime == 60)
	{
		Lottery(25);
	}
	if (m_deltaTime == 90)
	{
		Lottery(50);
	}
	if (m_deltaTime == 120)
	{
		Lottery(75);
	}
	if (m_deltaTime == 150)
	{
		Lottery(100);
	}
}

// 確率でステート変更
void MoveState::Lottery(short pro)
{
	if (GetRand(100) < pro)
	{
		p_stateManager->StateChangeRequest(StateType::Warp);
	}
}


// 終了
void MoveState::Terminate()
{
	// 回転方向切り替え
	p_strategyManager->p_currentStrategy->ChangeDirection();
}