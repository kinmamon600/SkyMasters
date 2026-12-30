#pragma once

#include "SceneBase.h"
#include "../Actor/Actor.h"

#include <array>
#include <memory>

class MenuScene : public SceneBase
{
public:
	MenuScene(SceneManager* sceneManager, GameManager* gameManager, ResourceManager* resourceManager)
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
    std::unique_ptr<Actor> m_buttonManager;

    std::array<int, 4> m_buttonHandle{};  // ボタンのハンドル
    int m_backgroundHandle = -1;
    int m_selectLogoHandle = -1;
    int m_operatingInstructionsHandle = -1; // 操作方法

    // 操作方法の表示位置Y方向オフセット
    short m_operatingInstructionsOffsetY = -50;
};