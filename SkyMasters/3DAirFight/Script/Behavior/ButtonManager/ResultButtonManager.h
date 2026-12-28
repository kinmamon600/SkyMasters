#pragma once
#include "Component/Component.h"
#include "Component/ComponentUpdateOrder.h"

class Actor;
class SceneBase;

class ResultButtonManager : public Component
{
public:
	ResultButtonManager(Actor* owner,SceneBase* base)
		:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour)),m_sb(base) {}

	void Update()override;

private:
	SceneBase* m_sb;
};