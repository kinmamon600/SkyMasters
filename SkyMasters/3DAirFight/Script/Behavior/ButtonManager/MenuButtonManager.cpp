#include"MenuButtonManager.h"
#include"../../Component/Input.h"
#include"../../Component/Sound.h"
#include"../../Component/Transform.h"
#include"../../Component/Canvas/Button.h"
#include"../../Scene/SceneBase.h"

MenuButtonManager::MenuButtonManager(Actor* owner, SceneBase* base, std::array<Actor*, 4>button)
	:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour))
{
	m_sb = base;
	m_button = button;

	for (short i = 0;i < m_button.size();i++)
	{
		Button* button = m_button[i]->GetComponent<Button>();
		button->SetFunc([this, i] {PushButton(i + 1);});
		button->SetSelected(i == m_currentButton);
	}
};

void MenuButtonManager::Update()
{
	Input* inComp = m_owner->GetComponent<Input>();
	Sound* se = m_owner->GetComponent<Sound>();

	// 選択中のボタンのサイズ変更
	for (short i = 0; i < 4; i++)
	{
		Transform* tr = m_button[i]->GetComponent<Transform>();
		tr->SetScale(VGet(0.25f, 0.25f, 0.0f));
		if (i == m_currentButton)
		{
			tr->SetScale(VGet(0.35f, 0.35f, 0.0f));
		}
	}

	// 右入力
	if (inComp->GetButtonDown(Input::Button::RIGHT) /* || inComp->GetAnalog(Input::Analog::LX) > 0*/)
	{
		se->PlaySE(SE::Pick_Slide);

		m_currentButton++;

		m_currentButton = (m_currentButton + MenuButtonType::Count) % MenuButtonType::Count;

		for (short i = 0;i < m_button.size();i++)
		{
			Button* button = m_button[i]->GetComponent<Button>();
			button->SetSelected(i == m_currentButton);
		}
	}

	// 左入力
	if (inComp->GetButtonDown(Input::Button::LEFT) /* || inComp->GetAnalog(Input::Analog::LX) < 0*/)
	{
		se->PlaySE(SE::Pick_Slide);

		m_currentButton--;

		m_currentButton = (m_currentButton + MenuButtonType::Count) % MenuButtonType::Count;

		for (short i = 0;i < m_button.size();i++)
		{
			Button* button = m_button[i]->GetComponent<Button>();
			button->SetSelected(i == m_currentButton);
		}
	}

	// キャンセル
	if (inComp->GetButtonDown(Input::Button::SOUTH))
	{
		se->PlaySE(SE::Cancel_Button);
		m_sb->RequestSceneChange();

		m_ok = false;
	}
}

// 遊ぶ人数をセット
void MenuButtonManager::SetPlayerNum(short num)
{
	m_playerNum = num;
}

// 遊ぶ人数をゲット
int MenuButtonManager::GetPlayerNum()
{
	return m_playerNum;
}

// ボタンを押したときの処理
void MenuButtonManager::PushButton(short num)
{
	Sound* se = m_owner->GetComponent<Sound>();
	se->PlaySE(SE::OK_Button);
	m_sb->RequestSceneChange();

	m_ok = true;
	SetPlayerNum(num);
}