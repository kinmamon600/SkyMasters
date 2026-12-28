#include"FighterPickButtonManager.h"
#include"../../Screen/Screen.h"
#include"../../Component/Input.h"
#include"../../Component/Transform.h"
#include"../../Component/Sound.h"
#include"../../Component/Canvas/Image.h"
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
		m_load(loader),
		m_sb(base){}


void FighterPickButtonManager::Update()
{
	Input* inComp = m_owner->GetComponent<Input>();
	Transform* tr = m_owner->GetComponent<Transform>();
	Sound* slidSE = m_owner->GetComponent<Sound>();

	Image* bodyUIComp = m_bodyObject[bodyID]->GetComponent<Image>();
	bodyUIComp->SetGrphHandle(m_bodyHandles[bodyID]);
	Image* wingUIComp = m_wingObject[wingID]->GetComponent<Image>();
	wingUIComp->SetGrphHandle(m_wingHandles[wingID]);
	Image* diffUIComp = m_diffObject[diffuserID]->GetComponent<Image>();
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
			m_sb->RequestSceneChange();
			return;
		}

		pickParts = (pickParts + partsNum) % partsNum;
	}

	// キャンセル
	if (inComp->GetButtonDown(Input::Button::SOUTH))
	{
		slidSE->PlaySE(SE::Cancel_Button);

		pickParts--;

		pickParts = (pickParts + partsNum) % partsNum;
	}

	if (pickParts < partsNum)
	{
		tr->SetPosition(VGet(m_partsPosX[pickParts], m_partsPosY, 0.0f));
	}
	
	//switch (pickParts)
	//{
	//case Body:
	//	tr->SetPosition(VGet(Screen::Width / 4, m_partsPosY, 0.0f));
	//	break;
	//case Wing:
	//	tr->SetPosition(VGet((Screen::Width / 4) * 2, m_partsPosY, 0.0f));
	//	break;
	//case Diffuser:
	//	tr->SetPosition(VGet((Screen::Width / 4) * 3, m_partsPosY, 0.0f));
	//	break;
	//default:
	//	break;
	//}
}

// 選んだ機体だけ表示
void FighterPickButtonManager::BodyVisibleID()
{
	short dataNum = m_load.GetDataNum();

	for (short i = 0; i < dataNum; i++)
	{
		Image* bodyUIComp = m_bodyObject[i]->GetComponent<Image>();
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
		Image* wingUIComp = m_wingObject[i]->GetComponent<Image>();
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
		Image* diffUIComp = m_diffObject[i]->GetComponent<Image>();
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

// 各パーツの座標を設定する
void FighterPickButtonManager::SetPartsPositions(unsigned short x1, unsigned short x2, unsigned short x3, unsigned short y)
{
	m_partsPosX[0] = x1;
	m_partsPosX[1] = x2;
	m_partsPosX[2] = x3;
	m_partsPosY = y;
}
