#pragma once

#include "SceneBase.h"
#include "../Actor/Actor.h"
#include "../Component/ModelRenderer.h"
#include "../Game/GameManager.h"
#include "../Game/ResourceManager/ResourceManager.h"
#include "../Loader/EnemyLoader.h"
#include "../Loader/FighterDataLoader.h"
#include "../Loader/FighterPartsID.h"

#include<vector>
#include <memory>

/// <summary>
/// メインとなる戦闘シーン
/// </summary>
class GameScene : public SceneBase
{
public:
    // コンストラクタ
    GameScene(SceneManager* sceneManager, GameManager* gameManager,ResourceManager* resourceManager)
        : SceneBase(sceneManager, gameManager, resourceManager) {};

    // ロードの準備
    //bool PrepareLoadData();

    // 読み込み
    bool Load() override;

    // 初期化
    void Initialize() override;

    // 更新
    void Execute() override;

    // 終了
    SceneType Terminate() override;

private:
    // 機体のLoader
    FighterDataLoader m_fighterLoader;

    // 選択した機体のID
    FighterPartsID m_fpID;

    // 敵のLoader
    EnemyLoader m_enemyLoader;

    GameSceneResource m_resource;

    // 画像ハンドル
    int m_reticleImgHandle = -1;    // レティクルの画像ハンドル

    // ３Dモデルハンドル
/*    int m_bodyModel = -1;
    int m_wingModel = -1;
    int m_diffuserModel = -1;
    int playerModel = -1;
    int planeModel = -1;
    int m_beamModelHandle = -1;         // ビームのモデルハンドル
    int m_enemyBulletModelHandle = -1;  // 敵弾のモデルハンドル
    std::vector<int> m_enemyModel;

    // スカイボックスハンドル
    int skyHandel = -1;
    int skyTx = -1;

    // 機体のテクスチャマスク
    ModelRenderer::TextureMask m_fighterTexMaskBody = {};   // ボディ部分
    ModelRenderer::TextureMask m_fighterTexMaskCanopy = {}; // キャノピー部分
    ModelRenderer::TextureMask m_fighterTexMaskEmi = {};    // 発光部分

    std::vector<ModelRenderer::TextureMask> m_enemyTexMaskBody;   // 
    std::vector<ModelRenderer::TextureMask> m_enemyTexMaskEmi;    // 発光部分*/
};
