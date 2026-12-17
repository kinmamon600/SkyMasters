#include"Boss.h"

void Boss::Update()
{
	auto currentTime = std::chrono::high_resolution_clock::now();
	float m_deltaTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - m_previousTime).count();
	m_previousTime = currentTime;

	Lottery(60, StateType::Warp);
	Lottery(90, StateType::Warp);
	Lottery(120, StateType::Warp);
	Lottery(150, StateType::Warp);

	p_stateManager->Update();
}

// 確率でステート変更
StateType Boss::Lottery(short pro, StateType type)
{
	if (m_deltaTime == pro && m_canWarp)
	{
		if (GetRand(100) < 25)
		{
			p_stateManager->StateChangeRequest(type);
			m_canWarp = false;
		}
	}
}

short Boss::GetArmor()
{
	return m_armor;
}

void Boss::SetArmor(short num)
{
	m_armor = num;
}