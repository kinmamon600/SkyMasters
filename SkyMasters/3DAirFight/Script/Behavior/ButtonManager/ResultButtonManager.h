#pragma once
#include"Behavior/MonoBehavior.h"

class Actor;
class SceneBase;

class ResultButtonManager : public MonoBehavior
{
public:
	ResultButtonManager(Actor* owner,SceneBase* base)
		:MonoBehavior(owner),m_sb(base) {}

	void Update()override;

private:
	SceneBase* m_sb;
};