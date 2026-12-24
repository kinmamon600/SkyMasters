// ライブラリ・ヘッダ
#include "Game.h"
#include "GameManager.h"
#include "../Actor/Actor.h"
#include "../Scene/SceneManager.h"
#include "../Input/InputManager.h"
#include "SoundManager/SoundManager.h"
#include "../Component/ComponentManager.h"
#include "ObserverManager/ObserverManager.h"
#include "ResourceManager/ResourceManager.h"

// デストラクタ
Game::~Game()
{
	
}

// ゲームの初期化
void Game::Initialize() 
{
	// 各マネージャクラスの初期化
	p_sceneManager		= new SceneManager		{ this };
	p_inputManager		= new InputManager		{ this };
	p_componentManager	= new ComponentManager	{};
	p_soundManager		= new SoundManager		{};
	p_observerManager	= new ObserverManager	{};
	p_gameManager		= new GameManager		{};
	p_resourceManager   = new ResourceManager   { this };
}

// ゲームの更新
bool Game::Update()
{
	if (p_sceneManager->GetSceneType() == SceneType::Exit)
	{
		return false;
	}

	// 入力の更新
	// falseが返ってきたとき(コントローラが減った時等)は以降の処理を行わない
	//if (!UpdateInput()) { return; }
	UpdateInput();

	for (auto actor : p_actors)
	{
		if (actor->GetState() == Actor::EDead)
		{
			delete actor;
		}
	}

	// 保留状態のアクターを新規登録
	for (auto pending : p_pendingActors)
	{
		p_actors.emplace_back(pending);
	}
	p_pendingActors.clear();

    // シーンの更新
	SceneStep current_step = p_sceneManager->GetSceneStep();
    p_sceneManager->Update();

	if (current_step == SceneStep::Terminate)
	{
		p_componentManager->ClearComponents();
	}

	// ロード・初期化・シーン終了時はコンポーネント・アクターを更新しない
	if (current_step == SceneStep::Execute)
	{
		// コンポーネントの更新
		p_componentManager->Update();

		// アクターの更新
		for (Actor* act : p_actors)
		{
			act->Update();
		}
	}

	return true;
}

// ゲームの終了
// アクターやコンポーネントのメモリを解放する
void Game::Terminate()
{
	// 全アクターの解放
	// アクターの解放時に連鎖的にコンポーネントも解放される
	for (Actor* act : p_actors)
	{
		auto iter = std::find(p_actors.begin(), p_actors.end(), act);
		if (iter != p_actors.end())
		{
			p_actors.erase(iter);
			delete act;
		}
	}

	for (Actor* act : p_pendingActors)
	{
		auto iter = std::find(p_pendingActors.begin(), p_pendingActors.end(), act);
		if (iter != p_pendingActors.end())
		{
			p_pendingActors.erase(iter);
			delete act;
		}
	}

	// 各マネージャの解放
	delete p_sceneManager;
	p_sceneManager = nullptr;

	delete p_inputManager;
	p_inputManager = nullptr;

	delete p_componentManager;
	p_componentManager = nullptr;

	delete p_soundManager;
	p_soundManager = nullptr;

	delete p_observerManager;
	p_observerManager = nullptr;

	delete p_gameManager;
	p_gameManager = nullptr;
}

// 新規アクターの追加
void Game::AddActor(Actor* actor)
{
	// 保留に追加
	if (m_updatingActors)
	{
		p_pendingActors.emplace_back(actor);
	}
	else
	{
		p_actors.emplace_back(actor);
	}
}

// アクターの削除
void Game::RemoveActor(Actor* actor)
{
	// 保留中のActorに入っているか
	auto iter = std::find(p_pendingActors.begin(), p_pendingActors.end(), actor);
	if (iter != p_pendingActors.end())
	{
		// 配列の最後と入れ替えてからポップする
		std::iter_swap(iter, p_pendingActors.end() - 1);
		p_pendingActors.pop_back();
	}

	// Actorに入っているか
	iter = std::find(p_actors.begin(), p_actors.end(), actor);
	if (iter != p_actors.end())
	{
		// 配列の最後と入れ替えてからポップする
		std::iter_swap(iter, p_actors.end() - 1);
		p_actors.pop_back();
	}
}

// コンポーネントの追加
void Game::AddComponent(Component* component)
{
	p_componentManager->AddComponent(component);
}

// コンポーネントの削除
void Game::RemoveComponent(Component* component)
{
	p_componentManager->RemoveComponent(component);
}

// 全アクターの削除
void Game::RemoveActorAll()
{
	// 全アクターの解放
	// アクターの解放時に連鎖的にコンポーネントも解放される
	while (!p_actors.empty())
	{
		Actor* act = p_actors.back();
		delete act;
	}

	while (!p_pendingActors.empty())
	{
		Actor* act = p_pendingActors.back();
		delete act;
	}
}

// 入力管理クラスの取得
InputManager* Game::GetInputManager() const
{
	return p_inputManager;
}

// コンポーネント管理クラスの取得
ComponentManager* Game::GetComponentManager() const
{
	return p_componentManager;
}

// サウンド管理クラスの取得
SoundManager* Game::GetSoundManager() const
{
	return p_soundManager;
}

// 通知管理クラスの取得
ObserverManager* Game::GetObserverManager() const
{
	return p_observerManager;
}

// ゲーム管理クラスの取得
GameManager* Game::GetGameManager() const
{
	return p_gameManager;
}

// リソース管理クラスの取得
ResourceManager* Game::GetResourceManager() const
{
	return p_resourceManager;
}

// 全アクターの配列の参照取得
std::vector<Actor*>& Game::GetAllActors()
{
	return p_actors;
}

// 入力の更新
// 以降の処理の実行可否を返す
bool Game::UpdateInput()
{
	// ロード中の時は問答無用でtrue
	if (p_sceneManager->GetSceneStep() == SceneStep::Load)
	{
		return true;
	}

	// 前のフレームから引き続きコントローラ数が減っていたらゲームの実行処理を行わない
	// 変わりにコントローラの接続画面を表示
	if (p_inputManager->WasControllerRemoved())
	{
		p_inputManager->DispControllerSettingsWindow();
		return false;
	}

	// 入力の更新
	p_inputManager->Update();

	// このフレームからコントローラ数が減っていたらゲームの実行処理を行わない
	// 変わりにコントローラの接続画面を表示
	if (p_inputManager->WasControllerRemoved())
	{
		p_inputManager->DispControllerSettingsWindow();
		return false;
	}
}
