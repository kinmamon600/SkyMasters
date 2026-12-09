#include"TitleButtonManager.h"
#include"../../Component/Input.h"
#include"../../Component/Sound.h"
#include"../../Component/Transform.h"
#include"../../Scene/SceneBase.h"
#include"../../Component/Canvas/Button.h"

TitleButtonManager::TitleButtonManager(Actor* owner, SceneBase* base, Actor* start, Actor* end)
	:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour))
{
	m_sb = base;
	m_startButton = start;
	m_endButton = end;

	Button* startButton = m_startButton->GetComponent<Button>();
	startButton->SetFunc([this]() {StartButton();});
	startButton->SetSelected(true);
	Button* endButton = m_endButton->GetComponent<Button>();
	endButton->SetFunc([this]() {EndButton();});
	endButton->SetSelected(false);
};

void TitleButtonManager::Update()
{
	Input* inComp = m_owner->GetComponent<Input>();
	Sound* se = m_owner->GetComponent<Sound>();

	Transform* startTr = m_startButton->GetComponent<Transform>();
	Transform* endTr = m_endButton->GetComponent<Transform>();

	Button* startButton = m_startButton->GetComponent<Button>();
	Button* endButton = m_endButton->GetComponent<Button>();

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

		startButton->SetSelected(TitleButtonType::Start == m_currentButton);
		endButton->SetSelected(TitleButtonType::End == m_currentButton);
	}

	// 左入力
	if (inComp->GetButtonDown(Input::Button::LEFT) /* || inComp->GetAnalog(Input::Analog::LX) < 0*/)
	{
		se->PlaySE(SE::Pick_Slide);

		m_currentButton--;

		m_currentButton = (m_currentButton + TitleButtonType::Count) % TitleButtonType::Count;

		startButton->SetSelected(TitleButtonType::Start == m_currentButton);
		endButton->SetSelected(TitleButtonType::End == m_currentButton);
	}
}

// スタートボタンを押したときの処理
void TitleButtonManager::StartButton()
{
	Sound* se = m_owner->GetComponent<Sound>();
	se->PlaySE(SE::OK_Button);
	m_sb->RequestSceneChange();
}

// エンドボタンを押したときの処理
void TitleButtonManager::EndButton()
{
	Sound* se = m_owner->GetComponent<Sound>();
	se->PlaySE(SE::Cancel_Button);
	m_sb->RequestSceneChange();
}