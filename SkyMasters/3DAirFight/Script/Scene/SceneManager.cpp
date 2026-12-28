// ライブラリ・ヘッダ
#include<chrono>
#include<cmath>
#include"DxLib.h"

#include "SuperDxPhysics.h"

#include "SceneManager.h"
#include "../Game/Game.h"

// 各シーンクラスのヘッダ
#include "GameScene.h"
#include "TitleScene.h"
#include "MenuScene.h"
#include "FighterPickScene.h"
#include "BossScene.h"
#include "ResultScene.h"

// デストラクタ
SceneManager::~SceneManager()
{
	// シーンを解放
	if (p_currentScene != nullptr)
	{
		//delete currentScene;
		//currentScene = nullptr;
		p_currentScene.reset();
	}
}

// シーンの更新
void SceneManager::Update()
{
	switch (m_currentStep)
	{
	case SceneStep::Initialize:
		Initialize();
		break;

	case SceneStep::Execute:
		Execute();
		break;

	case SceneStep::Terminate:
		Terminate();
		break;

	case SceneStep::Load:
		Load();
		break;
	case SceneStep::Create:
		Create();
		break;
	default:
		break;
	}
}

// 現在のシーンタイプの取得
SceneStep SceneManager::GetSceneStep() const
{
	return m_currentStep;
}

// 現在のシーンタイプの取得
SceneType SceneManager::GetSceneType() const
{
	return m_currentSceneType;
}

// シーンの生成
void SceneManager::CreateScene()
{
	switch (m_currentSceneType)
	{
	case SceneType::TitleScene:
		p_currentScene = std::make_unique<TitleScene>(this, p_game->GetGameManager(), p_game->GetResourceManager());
		break;

	case SceneType::MenuScene:
		p_currentScene = std::make_unique<MenuScene>(this, p_game->GetGameManager(), p_game->GetResourceManager());
		break;

	case SceneType::FighterPickScene:
		p_currentScene = std::make_unique<FighterPickScene>(this, p_game->GetGameManager(), p_game->GetResourceManager());
		break;

	case SceneType::GameScene:
		p_currentScene = std::make_unique<GameScene>(this, p_game->GetGameManager(),p_game->GetResourceManager());
		break;

	case SceneType::BossScene:
		p_currentScene = std::make_unique<BossScene>(this, p_game->GetGameManager(), p_game->GetResourceManager());
		break;

	case SceneType::ResultScene:
		p_currentScene = std::make_unique<ResultScene>(this, p_game->GetGameManager(), p_game->GetResourceManager());
		break;

	case SceneType::Exit:
		break;

	default:
		break;
	}
}

void SceneManager::Create()
{
	if (p_currentScene == nullptr)
	{
		CreateScene();

		// シーン生成に失敗したとき用
		if (p_currentScene == nullptr)
		{
			return;
		}
	}
	m_loadCheck = true;

	m_currentStep = SceneStep::Load;
}

// 現在シーンの初期化
void SceneManager::Initialize()
{
	p_currentScene->Initialize();
	m_currentStep = SceneStep::Execute;
}

// 現在シーンの更新
void SceneManager::Execute()
{
	// シーン更新
	p_currentScene->Execute();

	// シーン遷移のリクエストがあればシーン終了
	if (p_currentScene->IsSceneChangeRequested())
	{
		m_currentStep = SceneStep::Terminate;
	}
}

// 現在シーンの終了
void SceneManager::Terminate()
{
	// シーンのリセット
	SceneType nextSceneType = p_currentScene->Terminate();
	//delete currentScene;
	//currentScene = nullptr;
	p_currentScene.reset();

	p_game->RemoveActorAll();

	// 物理世界のリセット
	SDP::ResetPhysicsWorld();

	// 次のシーンを設定
	m_currentSceneType = nextSceneType;
	m_currentStep = SceneStep::Create;
}

// 現在シーンの読み込み
void SceneManager::Load()
{
	if (m_loadCheck)
	{
		SetUseASyncLoadFlag(TRUE);

		m_check = p_currentScene->Load();

		SetUseASyncLoadFlag(FALSE);

		m_loadCheck = false;
	}

	// シーンの読み込み状況を確認
	if (GetASyncLoadNum() == 0)
	{
		if (m_check)
		{
			m_currentStep = SceneStep::Initialize;
		}
		else
		{
			m_currentSceneType = SceneType::Exit;
		}
	}
	else
	{
		DrawLoading();
	}

#if 0
	// 非同期処理開始  過去の産物
	if (!isLoadStarted)
	{
		SceneBase* scene = p_currentScene.get();
	
		loadTask = std::async(std::launch::async, [scene]()
		{
			return scene->Load();
		});
	
		isLoadStarted = true;
	}
	
	// 非同期処理完了の確認
	if (loadTask.valid() && loadTask.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
	{
		// 非同期処理の終了を受け取る
		bool loadSucceeded = loadTask.get();
		isLoadStarted = false;
	
		if (loadSucceeded)
		{
			// 読み込み成功時のみ初期化
			currentStep = SceneStep::Initialize;
		}
		else
		{
			p_currentScene.reset();
			currentSceneType = SceneType::Exit;
		}
	}
	else
	{
		DrawLoading();
	}
#endif
}

// ゲームの取得
Game* SceneManager::GetGame() const
{
	return p_game;
}

// Loadingクルクルの表示
void SceneManager::DrawLoading()
{
	const int centerX = 640;
	const int centerY = 360;
	const int radius = 30;
	const int dotCount = 8;

	for (int i = 0; i < dotCount; i++)
	{
		// １個ずつ円周上の配置
		double angle = (m_loadingAngle + i * 360 / dotCount) * DX_PI / 180.0;

		int x = centerX + static_cast<int>(std::cos(angle) * radius);
		int y = centerY + static_cast<int>(std::sin(angle) * radius);

		// 後ろの円ほど薄い色
		int brightness = 80 + i * 22;
		if (brightness > 255)
		{
			brightness = 255;
		}

		// 次のフレームで回転させる
		DrawCircle(x, y, 5, GetColor(brightness, brightness, brightness), TRUE);
	}

	m_loadingAngle = (m_loadingAngle + 6) % 360;
}