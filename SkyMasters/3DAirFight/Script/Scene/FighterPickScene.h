#pragma once

#include"SceneBase.h"
#include"../Game/GameManager.h"
#include"../Actor/Actor.h"
#include"../Loader/FighterDataLoader.h"
#include<vector>

class FighterPickScene : public SceneBase
{
public:
	FighterPickScene(SceneManager* sceneManager, GameManager* gameManager, ResourceManager* resourceManager)
        : SceneBase(sceneManager, gameManager, resourceManager) {};

    // ロードの準備
    bool PrepareLoadData();

    // 読み込み
    bool Load() override;

    // 初期化
    void Initialize() override;

    // 更新
    void Execute() override;

    // 終了
    SceneType Terminate() override;

private:
    std::unique_ptr<Actor> m_buttonManagerObject;    // ボタンマネージャー

    // 各パーツの画像ハンドル
    std::vector<int> m_bodyHandles;
    std::vector<int> m_wingHandles;
    std::vector<int> m_diffuserHandles;

    // 機体データのLoader
    FighterDataLoader m_loader;

    int pickUI = -1;
    int backgroundHandle = -1;
};
