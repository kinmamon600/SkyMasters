#include "Actor.h"
#include "../Game/Game.h"
#include "../Component/Component.h"
#include <algorithm>
#include"DxLib.h"

Actor::Actor(Game* game)
	:m_state(EActive)
	, p_game(game)
{
	p_game->AddActor(this);
	//printfDx("Actorコンストラクタが呼ばれたよ\n");
}

Actor::~Actor()
{
	//printfDx("芥のデストラクタが呼ばれたよ\n");
	p_game->RemoveActor(this);
	// デストラクタがRemoveComponentを呼びループするため削除が必要
	while (!p_components.empty())
	{
		delete p_components.back();
	}
}

void Actor::Update()
{
	if (m_state == EActive)
	{
		//UpdateComponents();
		UpdateActor();
	}
}

//void Actor::UpdateComponents()
//{
//	for (auto comp : mComponents)
//	{
//		comp->Update();
//	}
//}

void Actor::UpdateActor()
{

}

// コンポーネント管理クラスの取得
ComponentManager* Actor::GetComponentManager() const
{
	return p_game->GetComponentManager();
}

// レイヤーの取得
ActorLayer Actor::GetLayer() const
{
	return m_layer;
}

// アクターの設定
void Actor::SetLayer(ActorLayer layer)
{
	m_layer = layer;
}

void Actor::AddComponent(Component* component)
{
	p_game->AddComponent(component);

	//ソート済みベクター内で挿入位置を見つける
	//（自分より順序が高い最初の要素）
	int myOrder = component->GetUpdateOrder();
	auto iter = p_components.begin();
	for (;iter != p_components.end();++iter)
	{
		if (myOrder < (*iter)->GetUpdateOrder())
		{
			break;
		}
	}

	// イテレーターの位置の前に要素を挿入する
	p_components.insert(iter, component);
}

void Actor::RemoveComponent(Component* component)
{
	p_game->RemoveComponent(component);

	auto iter = std::find(p_components.begin(), p_components.end(), component);
	if (iter != p_components.end())
	{
		p_components.erase(iter);
	}
}
