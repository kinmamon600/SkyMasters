#include"StanWarpState.h"
#include"Component/Transform.h"
#include"../Boss.h"

void StanWarpState::Initialize()
{
	Transform* tr = p_stateManager->GetBoss()->GetOwner()->GetComponent<Transform>();
	tr->SetPosition(VGet(3000.0f, WorldSettings::FloorHeight + 150.0f, 0.0f));

	p_stateManager->StateChangeRequest(StateType::Move);
}

void StanWarpState::Execute()
{

}

void StanWarpState::Terminate()
{

}