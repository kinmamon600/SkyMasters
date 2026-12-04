#pragma once

#include"../../Actor/Actor.h"
#include"../../Component/Component.h"
#include"../../Component/ComponentUpdateOrder.h"
#include"../../Component/Input.h"
#include"../../Scene/SceneBase.h"

class MenuButtonManager : public Component
{
public:
	MenuButtonManager(Actor* owner, SceneBase* base)
		:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour)) {
		sb = base;
	};

	void Update()override;

	void SetPlayerNum(short num);

	int GetPlayerNum();

	enum MenuButtonType
	{
		One,
		Two,
		Three,
		Four,
		Count,
	};

	unsigned short m_currentButton = One;

	bool m_ok = true;

	short m_id = -1;

private:
	SceneBase* sb;

	short m_playerNum = -1;
};