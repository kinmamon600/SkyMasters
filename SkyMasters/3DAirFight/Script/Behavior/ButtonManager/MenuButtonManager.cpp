#include"MenuButtonManager.h"
#include"../../Component/Input.h"
#include"../../Component/Sound.h"
#include"../../Component/Transform.h"
#include"../../Scene/SceneBase.h"

void MenuButtonManager::Update()
{
	Input* inComp = m_owner->GetComponent<Input>();
	Sound* se = m_owner->GetComponent<Sound>();

	// 選択中のボタンのサイズ変更
	for (short i = 0; i < 4; i++)
	{
		Transform* tr = m_button[i]->GetComponent<Transform>();
		tr->SetScale(VGet(1.5f, 1.5f, 0.0f));
		if (i == m_currentButton)
		{
			tr->SetScale(VGet(2.0f, 2.0f, 0.0f));
		}
	}

	// 右入力
	if (inComp->GetButtonDown(Input::Button::RIGHT) /* || inComp->GetAnalog(Input::Analog::LX) > 0*/)
	{
		se->PlaySE(SE::Pick_Slide);

		m_currentButton++;

		m_currentButton = (m_currentButton + MenuButtonType::Count) % MenuButtonType::Count;
	}

	// 左入力
	if (inComp->GetButtonDown(Input::Button::LEFT) /* || inComp->GetAnalog(Input::Analog::LX) < 0*/)
	{
		se->PlaySE(SE::Pick_Slide);

		m_currentButton--;

		m_currentButton = (m_currentButton + MenuButtonType::Count) % MenuButtonType::Count;
	}

	// 決定
	if (inComp->GetButtonDown(Input::Button::EAST))
	{
		se->PlaySE(SE::OK_Button);
		m_sb->RequestSceneChange();

		m_ok = true;

		switch (m_currentButton)
		{
		case MenuButtonManager::MenuButtonType::One:
			SetPlayerNum(1);
			break;

		case MenuButtonManager::MenuButtonType::Two:
			SetPlayerNum(2);
			break;

		case MenuButtonManager::MenuButtonType::Three:
			SetPlayerNum(3);
			break;

		case MenuButtonManager::MenuButtonType::Four:
			SetPlayerNum(4);
		break;

		default:
			break;
		}
	}

	if (inComp->GetButtonDown(Input::Button::SOUTH))
	{
		se->PlaySE(SE::Cancel_Button);
		m_sb->RequestSceneChange();

		m_ok = false;
	}
}

void MenuButtonManager::SetPlayerNum(short num)
{
	m_playerNum = num;
}

int MenuButtonManager::GetPlayerNum()
{
	return m_playerNum;
}