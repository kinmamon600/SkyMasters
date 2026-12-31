#include "WarpState.h"
#include "../Strategey/MoveStrategyManager.h"
#include "StateManager.h"
#include "Actor/Actor.h"
#include "../Boss.h"
#include "Component/Transform.h"

WarpState::WarpState(StateManager* state, MoveStrategyManager* strategy) :StateBase(state), p_strategyManager(strategy)
{ 
	p_fighter = p_strategyManager->GetBoss()->p_fighter; 
}

void WarpState::Initialize()
{
	Transform* bossTr = p_strategyManager->GetBoss()->GetOwner()->GetComponent<Transform>();
	VECTOR bossPos = bossTr->GetPosition();
	float maxDistance = 0;
	Actor* fighter = p_fighter[0];

	for (short i = 0;i < p_fighter.size();i++)
	{
		Transform* tr = p_fighter[i]->GetComponent<Transform>();
		VECTOR pos = tr->GetPosition();

		VECTOR dis = VSub(bossPos, pos);
		float distance = VSize(dis);

		if (distance > maxDistance)
		{
			maxDistance = distance;
			fighter = p_fighter[i];
		}
	}

	Transform* tr = fighter->GetComponent<Transform>();
	VECTOR pos = tr->GetPosition();
	m_warpPoint = p_strategyManager->p_currentStrategy->GetClosestPosition(pos);
	bossTr->SetPosition(m_warpPoint);

	p_stateManager->StateChangeRequest(StateType::Move);
}

void WarpState::Execute()
{

}

void WarpState::Terminate()
{
	Transform* bossTr = p_strategyManager->GetBoss()->GetOwner()->GetComponent<Transform>();
	bossTr->SetRotation(VGet(0.0f, 180.0f, 0.0f));
}