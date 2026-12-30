#pragma once
#include<memory>

#include "SceneBase.h"

class Actor;

class TitleScene :public SceneBase
{
public:
    TitleScene(SceneManager* sceneManager, GameManager* gameManager, ResourceManager* resourceManager)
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
    std::unique_ptr<Actor> m_buttonManagerObject;    // ボタンマネージャー

    // 画像ハンドル
    int m_startHandle = -1;                 // スタートボタン
    int m_bossHandle = -1;                  // ボスボタン
    int m_endHandle = -1;                   // エンドボタン
    int m_backgroundHandle = -1;            // 背景
    int m_titleHandle = -1;                 // タイトルロゴ
    int m_operatingInstructionsHandle = -1; // 操作方法

    // 操作方法の表示位置Y方向オフセット
    short m_operatingInstructionsOffsetY = -50;
};