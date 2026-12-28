#pragma once

#include "SceneBase.h"
#include "../Actor/Actor.h"

class ResultScene :public SceneBase
{
public:
    ResultScene(SceneManager* sceneManager, GameManager* gameManager, ResourceManager* resourceManager)
        : SceneBase(sceneManager, gameManager, resourceManager) {}

    // 読み込み
    bool Load() override;

    // 初期化
    void Initialize() override;

    // 更新
    void Execute() override;

    // 終了
    SceneType Terminate() override;

private:
    int m_logoHandle = -1;       // ロゴ
    int m_backgroundHandle = -1;   // 背景
};