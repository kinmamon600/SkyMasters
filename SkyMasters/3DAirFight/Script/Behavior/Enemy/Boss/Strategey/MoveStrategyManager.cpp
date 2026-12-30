#include "MoveStrategyManager.h"
#include "CircleMoveStrategy.h"
#include "EllipseMoveStrategy.h"
#include "FigureEightMoveStrategy.h"
#include "../Boss.h"

MoveStrategyManager::MoveStrategyManager(Boss* boss) : p_boss(boss) 
{
	p_currentStrategy = std::make_unique<CircleMoveStrategy>(p_boss);
	p_currentStrategy->Initialize();
}

void MoveStrategyManager::Update()
{
	p_currentStrategy->Execute();

	if (m_strategyChangeRequest)
	{
		m_strategyChangeRequest = false;
		ChangeStrategy(m_currentStrategyType);
	}
}

// ゲームの取得
Boss* MoveStrategyManager::GetBoss() const
{
	return p_boss;
}

// ストラテジーの変更
void MoveStrategyManager::ChangeStrategy(StrategyType newStrategy)
{
	if (p_currentStrategy)
	{
		p_currentStrategy->Terminate();
	}

	switch (newStrategy)
	{
	case StrategyType::CircleMoveStrategy:
		p_currentStrategy = std::make_unique<CircleMoveStrategy>(p_boss);
		break;
	case StrategyType::EllipseMoveStrategy:
		p_currentStrategy = std::make_unique<EllipseMoveStrategy>(p_boss);
		break;
	case StrategyType::FigureEightMoveStrategy:
		p_currentStrategy = std::make_unique<FigureEightMoveStrategy>(p_boss);
		break;
	}

	if (p_currentStrategy)
	{
		p_currentStrategy->Initialize();
	}
}

// ストラテジーの変更を要請
void MoveStrategyManager::StrategyChangeRequest(StrategyType newStrategy)
{
	m_currentStrategyType = newStrategy;
	m_strategyChangeRequest = true;
}