#pragma once

#include"SceneBase.h"
#include"../Game/GameManager.h"
#include"../Actor/Actor.h"
#include"../Loader/FighterDataLoader.h"
#include<vector>

#include "Component/ModelRenderer.h"

class FighterPickScene : public SceneBase
{
public:
    // コンストラクタ
	FighterPickScene(SceneManager* sceneManager, GameManager* gameManager, ResourceManager* resourceManager)
        : SceneBase(sceneManager, gameManager, resourceManager) {};

    // デストラクタ
    ~FighterPickScene(){}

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
    std::unique_ptr<Actor> m_buttonManagerObject[4];    // ボタンマネージャー

    // 各パーツの画像ハンドル
    std::vector<int> m_bodyImgHandles;
    std::vector<int> m_wingImgHandles;
    std::vector<int> m_diffuserImgHandles;

    // 各パーツのモデルハンドル
    std::vector<int> m_bodyModelHandles;
    std::vector<int> m_wingModelHandles;
    std::vector<int> m_diffuserModelHandles;

    // 自機のテクスチャマスク
    ModelRenderer::TextureMask m_difTxMask;
    ModelRenderer::TextureMask m_canopyTxMask;
    ModelRenderer::TextureMask m_emiTxMask;

    // 機体データのLoader
    FighterDataLoader m_loader;

    int pickUI = -1;
    int backgroundHandle = -1;
    int m_operatingInstructionsHandle = -1; // 操作方法

    // 操作方法の表示位置Y方向オフセット
    short m_operatingInstructionsOffsetY = -94;
};
