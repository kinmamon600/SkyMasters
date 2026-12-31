#pragma once
#include <memory>

#include "SceneBase.h"
#include "../Actor/Actor.h"
#include "../Game/GameManager.h"
#include "../Game/ResourceManager/ResourceManager.h"
#include "../Loader/EnemyLoader.h"
#include "../Loader/FighterDataLoader.h"
#include "../Loader/FighterPartsID.h"

class Transform;
class Boss;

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
    Boss* m_boss = nullptr;
    Transform* m_bossTr = nullptr;

    // 画像ハンドル
    int m_reticle1ImgHandle = -1;                       // レティクルの画像ハンドル
    int m_reticle2ImgHandle = -1;
    int m_lockOnIconImgHandle = -1;                     // ロックオンアイコンの画像ハンドル
    int m_hpGaugeImgHandle = -1;                        // HPゲージの画像ハンドル
    int m_hpFrameImgHandle = -1;                        // HPゲージのフレームの画像ハンドル
    int m_playerIconImgHandles[4] = { -1, -1, -1, -1 }; // プレイヤーアイコンの画像ハンドル

    std::vector<int> m_explosionImgHandles = {};        // 爆発エフェクトの画像ハンドル
};
