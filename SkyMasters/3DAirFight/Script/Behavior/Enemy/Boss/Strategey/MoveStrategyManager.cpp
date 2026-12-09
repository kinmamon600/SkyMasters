#include"MoveStrategyManager.h"

MoveStrategyManager::MoveStrategyManager(Boss* boss) : p_boss(boss) 
{
	p_currentStrategy->Initialize();
}

void MoveStrategyManager::Update()
{
	p_currentStrategy->Execute();
}

// ゲームの取得
Boss* MoveStrategyManager::GetBoss() const
{
	return p_boss;
}