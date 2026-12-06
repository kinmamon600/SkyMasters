#include"TitleButtonManager.h"
#include"../../Component/Input.h"
#include"../../Component/Sound.h"
#include"../../Component/Transform.h"
#include"../../Scene/SceneBase.h"

void TitleButtonManager::Update()
{
	Input* inComp = m_owner->GetComponent<Input>();
	Sound* se = m_owner->GetComponent<Sound>();

	Transform* startTr = m_startButton->GetComponent<Transform>();
	Transform* endTr = m_endButton->GetComponent<Transform>();

	// 選択されているボタンのサイズを大きくする
	switch (m_currentButton)
	{
	case TitleButtonManager::TitleButtonType::Start:
		startTr->SetScale(VGet(0.25f, 0.25f, 0.0f));
		endTr->SetScale(VGet(0.2f, 0.2f, 0.0f));
		break;
	case TitleButtonManager::TitleButtonType::End:
		endTr->SetScale(VGet(0.25f, 0.25f, 0.0f));
		startTr->SetScale(VGet(0.2f, 0.2f, 0.0f));
		break;
	default:
		break;
	}

	// 右入力
	if (inComp->GetButtonDown(Input::Button::RIGHT) /* || inComp->GetAnalog(Input::Analog::LX) > 0*/)
	{
		se->PlaySE(SE::Pick_Slide);

		m_currentButton++;

		m_currentButton = (m_currentButton + TitleButtonType::Count) % TitleButtonType::Count;
	}

	// 左入力
	if (inComp->GetButtonDown(Input::Button::LEFT) /* || inComp->GetAnalog(Input::Analog::LX) < 0*/)
	{
		se->PlaySE(SE::Pick_Slide);

		m_currentButton--;

		m_currentButton = (m_currentButton + TitleButtonType::Count) % TitleButtonType::Count;
	}

	// 決定
	if (inComp->GetButtonDown(Input::Button::EAST))
	{
		switch (m_currentButton)
		{
		case TitleButtonManager::TitleButtonType::Start:
		{
			se->PlaySE(SE::OK_Button);
			m_sb->RequestSceneChange();
		}
			break;
		case TitleButtonManager::TitleButtonType::End:
		{
			se->PlaySE(SE::Cancel_Button);
			m_sb->RequestSceneChange();
		}
			break;
		default:
			break;
		}
	}
}