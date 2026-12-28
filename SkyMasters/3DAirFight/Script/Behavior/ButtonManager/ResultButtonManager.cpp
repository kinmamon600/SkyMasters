#include "ResultButtonManager.h"
#include "Scene/SceneBase.h"
#include "Component/Input.h"
#include "Component/Sound.h"
#include "Actor/Actor.h"

void ResultButtonManager::Update()
{
	Input* inComp = m_owner->GetComponent<Input>();
	Sound* slidSE = m_owner->GetComponent<Sound>();

	// 決定
	if (inComp->GetButtonDown(Input::Button::EAST))
	{
		slidSE->PlaySE(SE::OK_Button);
		m_sb->RequestSceneChange();
	}
}