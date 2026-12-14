#include"MoveState.h"
#include"../Strategey/MoveStrategy.h"

// 初期化
void MoveState::Initialize()
{

}

// 更新
void MoveState::Execute()
{
	p_strategyManager->Update();
}

// 終了
void MoveState::Terminate()
{
	// 回転方向切り替え
	p_strategyManager->p_currentStrategy->ChangeDirection();
}