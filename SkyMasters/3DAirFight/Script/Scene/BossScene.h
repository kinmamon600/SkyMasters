#pragma once

#include "SceneBase.h"
#include "../Actor/Actor.h"
#include "../Component/ModelRenderer.h"
#include "../Game/GameManager.h"
#include "../Game/ResourceManager/ResourceManager.h"
#include "../Loader/EnemyLoader.h"
#include "../Loader/FighterDataLoader.h"
#include "../Loader/FighterPartsID.h"

class Transform;

#include<vector>
#include <memory>

class BossScene : public SceneBase
{
public:
    // コンストラクタ
    BossScene(SceneManager* sceneManager, GameManager* gameManager, ResourceManager* resourceManager)
        : SceneBase(sceneManager, gameManager, resourceManager) {};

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

    // リソース管理クラス
    BossSceneResource m_resource;

    // ボスのアクター
    std::unique_ptr<Actor> m_bossObj = nullptr;
    Transform* m_bossTr = nullptr;

    // 画像ハンドル
    int m_reticleImgHandle = -1;    // レティクルの画像ハンドル
    int m_hpGaugeImgHandle = -1;
};
