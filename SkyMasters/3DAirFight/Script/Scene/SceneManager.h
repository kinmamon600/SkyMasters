#ifndef _SCENEMANAGER_H
#define _SCENEMANAGER_H

// ライブラリ・ヘッダ
#include "SuperDxPhysics.h"
#include "SceneDefine.h"
#include "SceneBase.h"
#include "Game/Game.h"

#include <memory>
#include <future>

/// <summary>
/// シーンを管理する
/// </summary>
class SceneManager {
public:
	// コンストラクタ
	SceneManager(Game* game) : p_game(game){}

	// デストラクタ
	~SceneManager();
	
	// シーンの更新
	void Update();

	// 現在の処理段階の取得
	SceneStep GetSceneStep() const;

	// 現在のシーンタイプの取得
	SceneType GetSceneType() const;

	// ゲームの取得
	Game* GetGame() const;

	// Lodingクルクルの描画
	void DrawLoading();

private:
	// ゲーム
	Game* p_game;

	// 現在のシーン
	std::unique_ptr<SceneBase> p_currentScene = nullptr;

	// 現在のシーンタイプ
	SceneType m_currentSceneType = SceneType::ResultScene;

	// 現在の処理段階
	SceneStep m_currentStep = SceneStep::Create;

	// シーンの生成
	void CreateScene();

	// シーンの作成
	void Create();

	// 現在シーンの読み込み
	void Load();

	// 現在シーンの初期化
	void Initialize();

	// 現在シーンの実行
	void Execute();

	// 現在シーンの終了
	void Terminate();

	// 非同期処理の管理
	//std::future<bool>loadTask;		// 非同期処理完了を確認
	//bool isLoadStarted = false;		// 非同期処理を開始したか記録

	// ロードアニメーションの管理
	int m_loadingAngle = 0;

	// ロード中か確認
	bool m_loadCheck = true;

	// ロードが成功したか
	bool m_check = false;
};

#endif