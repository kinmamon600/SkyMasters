#pragma once

// ライブラリ・ヘッダ
#include <vector>

#include "ActorLayer.h"

// 前方宣言
class Game;
class Component;
class ComponentManager;

class Actor
{
public:
	enum State
	{
		EActive,
		EPaused,
		EDead
	};

	Actor(Game* game);
	virtual ~Actor();

	// Update
	void Update();
	//void UpdateComponents();
	virtual void UpdateActor();

	State GetState() const { return m_state; }
	void SetState(State state) { m_state = state; }

	// レイヤーの取得
	ActorLayer GetLayer() const;

	// アクターの設定
	void SetLayer(ActorLayer layer);

	Game* GetGame() { return p_game; }

	// コンポーネント管理クラスの取得
	ComponentManager* GetComponentManager() const;

	// コンポーネントの追加と削除
	void AddComponent(Component* component);
	void RemoveComponent(Component* component);

	template <typename T>
	T* GetComponent()
	{
		for (Component* component : p_components)
		{
			T* result = dynamic_cast<T*>(component);

			if (result != nullptr)
			{
				return result;
			}
		}
		return nullptr;
	}

private:
	State m_state;

	std::vector<Component*> p_components;
	Game* p_game;

	// 自身のレイヤー
	ActorLayer m_layer = ActorLayer::Default;
};
