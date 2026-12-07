#include"FighterPickButtonManager.h"
#include"../../Screen/Screen.h"
#include"../../Component/Input.h"
#include"../../Component/SpriteRenderer.h"
#include"../../Component/Transform.h"
#include"../../Component/Sound.h"
#include"../../Game/SoundManager/SoundLilst.h"

// コンストラクタ
FighterPickButtonManager::FighterPickButtonManager(Actor* owner,
	const std::vector<int> bodyHandles,
	const std::vector<int> wingHandles,
	const std::vector<int> diffuserHandles,
	const std::vector<Actor*> body,
	const std::vector<Actor*> wing,
	const std::vector<Actor*> diffuser,
	FighterDataLoader& loader,
	SceneBase* base)
	:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour)),
		m_bodyHandles(bodyHandles),
		m_wingHandles(wingHandles),
		m_diffuserHandles(diffuserHandles),
		m_bodyObject(body),
		m_wingObject(wing),
		m_diffObject(diffuser),
		m_load(loader)
{
	sb = base;
}


void FighterPickButtonManager::Update()
{
	Input* inComp = m_owner->GetComponent<Input>();
	Transform* tr = m_owner->GetComponent<Transform>();
	Sound* slidSE = m_owner->GetComponent<Sound>();

	SpriteRenderer* bodyUIComp = m_bodyObject[bodyID]->GetComponent<SpriteRenderer>();
	bodyUIComp->SetGrphHandle(m_bodyHandles[bodyID]);
	SpriteRenderer* wingUIComp = m_wingObject[wingID]->GetComponent<SpriteRenderer>();
	wingUIComp->SetGrphHandle(m_wingHandles[wingID]);
	SpriteRenderer* diffUIComp = m_diffObject[diffuserID]->GetComponent<SpriteRenderer>();
	diffUIComp->SetGrphHandle(m_diffuserHandles[diffuserID]);

	// 上入力
	if (inComp->GetButtonDown(Input::Button::UP) /* || inComp->GetAnalog(Input::Analog::LX) > 0*/)
	{
		slidSE->PlaySE(SE::Pick_Slide);

		switch (pickParts)
		{
		case Body:
			bodyID++;
			bodyID = (bodyID + m_load.GetDataNum()) % m_load.GetDataNum();
			BodyVisibleID();
			break;
		case Wing:
			wingID++;
			wingID = (wingID + m_load.GetDataNum()) % m_load.GetDataNum();
			WingVisibleID();
			break;
		case Diffuser:
			diffuserID++;
			diffuserID = (diffuserID + m_load.GetDataNum()) % m_load.GetDataNum();
			DiffuserVisibleID();
			break;
		//case Spw:
		//	spwID++;
		//	spwID = (spwID + m_load->GetDataNum()) % m_load->GetDataNum();
		//	break;
		default:
			break;
		}
	}

	// 下入力
	if (inComp->GetButtonDown(Input::Button::DOWN) /* || inComp->GetAnalog(Input::Analog::LX) < 0*/)
	{
		slidSE->PlaySE(SE::Pick_Slide);

		switch (pickParts)
		{
		case Body:
			bodyID--;
			bodyID = (bodyID + m_load.GetDataNum()) % m_load.GetDataNum();
			BodyVisibleID();
			break;
		case Wing:
			wingID--;
			wingID = (wingID + m_load.GetDataNum()) % m_load.GetDataNum();
			WingVisibleID();
			break;
		case Diffuser:
			diffuserID--;
			diffuserID = (diffuserID + m_load.GetDataNum()) % m_load.GetDataNum();
			DiffuserVisibleID();
			break;
			//case Spw:
			//	spwID--;
			//	spwID = (spwID + m_load->GetDataNum()) % m_load->GetDataNum();
			//	break;
		default:
			break;
		}
	}

	// 決定
	if (inComp->GetButtonDown(Input::Button::EAST))
	{
		slidSE->PlaySE(SE::OK_Button);

		pickParts++;

		if (pickParts == partsNum)
		{
			sb->RequestSceneChange();
			return;
		}

		pickParts = (pickParts + partsNum) % partsNum;

		switch (pickParts)
		{
		case Body:
			tr->SetPosition(VGet(Screen::Width / 4, Screen::Height / 2, 0.0f));
			break;
		case Wing:
			tr->SetPosition(VGet((Screen::Width / 4) * 2, Screen::Height / 2, 0.0f));
			break;
		case Diffuser:
			tr->SetPosition(VGet((Screen::Width / 4) * 3, Screen::Height / 2, 0.0f));
			break;
		default:
			break;
		}
	}

	// キャンセル
	if (inComp->GetButtonDown(Input::Button::SOUTH))
	{
		slidSE->PlaySE(SE::Cancel_Button);

		pickParts--;

		pickParts = (pickParts + partsNum) % partsNum;

		switch (pickParts)
		{
		case Body:
			tr->SetPosition(VGet(Screen::Width / 4, Screen::Height / 2, 0.0f));
			break;
		case Wing:
			tr->SetPosition(VGet((Screen::Width / 4) * 2, Screen::Height / 2, 0.0f));
			break;
		case Diffuser:
			tr->SetPosition(VGet((Screen::Width / 4) * 3, Screen::Height / 2, 0.0f));
			break;
		default:
			break;
		}
	}
}

// 選んだ機体だけ表示
void FighterPickButtonManager::BodyVisibleID()
{
	short dataNum = m_load.GetDataNum();

	for (short i = 0; i < dataNum; i++)
	{
		SpriteRenderer* bodyUIComp = m_bodyObject[i]->GetComponent<SpriteRenderer>();
		if (i == bodyID)
		{
			bodyUIComp->SetIsVisible(true);
		}
		else
		{
			bodyUIComp->SetIsVisible(false);
		}
	}
}

// 選んだ翼だけ表示
void FighterPickButtonManager::WingVisibleID()
{
	short dataNum = m_load.GetDataNum();

	for (short i = 0; i < dataNum; i++)
	{
		SpriteRenderer* wingUIComp = m_wingObject[i]->GetComponent<SpriteRenderer>();
		if (i == wingID)
		{
			wingUIComp->SetIsVisible(true);
		}
		else
		{
			wingUIComp->SetIsVisible(false);
		}
	}
}

// 選んだディフューザーだけ表示
void FighterPickButtonManager::DiffuserVisibleID()
{
	short dataNum = m_load.GetDataNum();

	for (short i = 0; i < dataNum; i++)
	{
		SpriteRenderer* diffUIComp = m_diffObject[i]->GetComponent<SpriteRenderer>();
		if (i == diffuserID)
		{
			diffUIComp->SetIsVisible(true);
		}
		else
		{
			diffUIComp->SetIsVisible(false);
		}
	}
}

// bodyIDを取得する
short FighterPickButtonManager::GetBodyID()
{
	return bodyID;
}

// wingIDを取得する
short FighterPickButtonManager::GetWingID()
{
	return wingID;
}

// diffuserIDを取得する
short FighterPickButtonManager::GetDiffuserID()
{
	return diffuserID;
}