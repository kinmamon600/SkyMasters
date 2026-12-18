#include"StanState.h"
#include"StateManager.h"
#include"../Boss.h"

void StanState::Initialize()
{

}

void StanState::Execute()
{
	auto currentTime = std::chrono::high_resolution_clock::now();
	m_deltaTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - m_previousTime).count();
	m_previousTime = currentTime;

	// ボス攻撃可能
	p_stateManager->GetBoss()->CanDamage(true);

	// 時間経過でステート変更
	if (m_deltaTime == 50)
	{
		p_stateManager->StateChangeRequest(StateType::StanWarp);
	}
}

void StanState::Terminate()
{
	// ボス攻撃不可能
	p_stateManager->GetBoss()->CanDamage(false);
}