#pragma once

#include "SceneBase.h"
#include "../Actor/Actor.h"

#include <vector>
#include <array>
#include <memory>

class MenuScene : public SceneBase
{
public:
	MenuScene(SceneManager* sceneManager, GameManager* gameManager) : SceneBase(sceneManager, gameManager){}

    // 読み込み
    bool Load() override;

    // 初期化
    void Initialize() override;

    // 更新
    void Execute() override;

    // 終了
    SceneType Terminate() override;

private:
    std::unique_ptr<std::array<Actor*,4>> m_button;
    std::unique_ptr<Actor> m_buttonManager;

    std::array<int, 4> m_buttonHandle{};  // ボタンのハンドル
    int backgroundHandle = -1;
    int titleHandle = -1;
};