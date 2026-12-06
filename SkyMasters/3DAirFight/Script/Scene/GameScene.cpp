// ライブラリ・ヘッダ
#include "GameScene.h"
#include "SceneManager.h"
#include "../Game/Game.h"
#include "../Game/SoundManager/SoundLilst.h"
#include "../World/WorldSettings.h"
#include "../Actor/ActorLayer.h"
#include "../Behavior/FightObserver.h"
#include "../Behavior/Enemy/Cannon.h"
#include "../Loader/FighterDataLoader.h"

#include<string>

// コンポーネントたち
#include "../Component/SkyboxRenderer.h"
#include "../Component/UIRenderer.h"
#include "../Component/ModelRenderer.h"
#include "../Component/Transform.h"
#include "../Component/Camera.h"
#include "../Component/Input.h"
#include "../Component/PhysicsColliderSphere.h"
#include "../Component/PhysicsColliderBox.h"
#include "../Component/PhysicsColliderCylinder.h"
#include "../Component/Fighter/Fighter.h"
#include "../Component/Fighter/Manual.h"
#include "../Component/FIghter/ManualCamera.h"
#include "../Component/FIghter/Automatic.h"
#include "../Component/FIghter/AutomaticCamera.h"
#include "../Component/Sound.h"


// ロードの準備
/*bool GameScene::PrepareLoadData()
{
    // CSV読み込み
    if (!m_enemyLoader.StatusLoad()) return false;
    if (!m_enemyLoader.TransformLoad()) return false;

    // 敵の種類数を取得
    int enemyTypeCount = m_enemyLoader.GetTypeCount();

    // 配列サイズ確保
    m_enemyModel.resize(enemyTypeCount);
    m_enemyTexMaskBody.resize(enemyTypeCount);
    m_enemyTexMaskEmi.resize(enemyTypeCount);

    return true;
}*/

// 読み込み
bool GameScene::Load()
{
    // ロードの準備呼ぶ
    //if (!PrepareLoadData()) { return false; }
    
    // CSV読み込み
    if (!m_enemyLoader.TransformLoad()) return false;

    // 各画像の読み込み
    m_reticleImgHandle = LoadGraph("../Sprites/Reticle.png");

    m_resource = p_resourceManager->GetGameSceneResource();

    /*std::string bodyModel = "../3DModel/BodyParts" + std::to_string(m_fpID.bodyID) + ".mv1";
    m_bodyModel = MV1LoadModel(bodyModel.c_str()); 
    std::string wingModel = "../3DModel/WingParts" + std::to_string(m_fpID.wingID) + ".mv1";
    m_wingModel = MV1LoadModel(wingModel.c_str());
    std::string diffuserModel = "../3DModel/DiffuserParts" + std::to_string(m_fpID.diffuserID) + ".mv1";
    m_diffuserModel = MV1LoadModel(diffuserModel.c_str());

    planeModel = MV1LoadModel("../3DModel/Plane.mv1");
    m_beamModelHandle = MV1LoadModel("../3DModel/Fighter_Bullet.mv1");
    m_enemyBulletModelHandle = MV1LoadModel("../3DModel/Enemy/Bullet/EnemyBullet_0.mv1");

    skyHandel = MV1LoadModel("../3DModel/SkyBox/SkyBox.mv1");
    skyTx = LoadGraph("../3DModel/SkyBox/SkyTx.png");

    // 機体のテクスチャマスク設定
    int dif_tx = LoadGraph("../Texture/FighterTextureCo.png");
    int canopy_tx = LoadGraph("../Texture/FighterTextureCanopy.png");
    int emi_tx = LoadGraph("../Texture/FighterTextureEm.png");
    m_fighterTexMaskBody = { dif_tx,
        GetColorF(0.4f, 0.4f, 0.4f, 1.0f),
        GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
        GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
        GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
        64.0f };
    m_fighterTexMaskCanopy = { canopy_tx,
        GetColorF(0.588f, 0.588f, 0.588f, 1.0f),
        GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
        GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
        GetColorF(0.275f, 0.314f, 0.431f, 1.0f),
        100.0f };
    m_fighterTexMaskEmi = { emi_tx,
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        0.0f };

    // 敵の種類分のテクスチャ読み込み
    int enemyTypeCount = m_enemyLoader.GetTypeCount();
    for (short i = 0; i < enemyTypeCount; i++)
    {
        std::string difEnemy = "../Texture/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + "_Diffuse.png";
        int difEnemy_tx = LoadGraph(difEnemy.c_str());
        std::string emiEnemy = "../Texture/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + "_Emissive.png";
        int emiEnemy_tx = LoadGraph(emiEnemy.c_str());
        m_enemyTexMaskBody[i] = {difEnemy_tx,
           GetColorF(0.4f, 0.4f, 0.4f, 1.0f),
           GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
           GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
           GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
           64.0f };
        m_enemyTexMaskEmi[i] = {emiEnemy_tx,
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            0.0f };
    }

    // 機体の読み込み
    m_fpID = p_gameManager->GetFighterPartsID();
    m_fighterLoader.LoadBody();
    m_fighterLoader.LoadWing();
    m_fighterLoader.LoadDiffuser();
    m_fighterLoader.LoadSpecialWeapon();*/

    // 敵の読み込み
    /*for (short i = 0; i < enemyTypeCount; i++)
    {
        std::string enemyModelHandle = "../3DModel/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + ".mv1";

        m_enemyModel[i] = MV1LoadModel(enemyModelHandle.c_str());
    }*/

    return true;
}

// 初期化
void GameScene::Initialize()
{
    printfDx("Ground: %d\n", m_resource.model.ground);

    // プレイヤーの生成
    Actor* p_players[4] = {};
    for (unsigned short i = 0; i < 4; ++i)
    {
        p_players[i] = new Actor(p_sceneManager->GetGame());
        MATRIX mat = MGetIdent();
        mat.m[3][0] = (float)(20 * i);
        mat.m[3][1] = WorldSettings::FloorHeight + 150.0f;
        mat.m[3][2] = 0;
        new Fighter(p_players[i], i + 1, mat, m_resource.model.beam, m_reticleImgHandle);

        ModelRenderer* mr = p_players[i]->GetComponent<ModelRenderer>();
        mr->AddTextureMask(m_resource.tex.dif);
        mr->AddTextureMask(m_resource.tex.canopy);
        mr->AddTextureMask(m_resource.tex.emi);
    }

    // スカイドームの生成
    Actor* skybox = new Actor(p_sceneManager->GetGame());
    SkyboxRenderer* skyComp = new SkyboxRenderer(skybox);
    skyComp->SetHandles(m_resource.model.skybox, m_resource.tex.skybox);

    // 地形の生成
    Actor* terrain = new Actor(p_sceneManager->GetGame());
    terrain->SetLayer(ActorLayer::Terrain);
    Transform* terrainTrComp = new Transform(terrain);
    terrainTrComp->SetPosition(VGet(0.0f, WorldSettings::FloorHeight, 0.0f));
    new PhysicsColliderBox(terrain, VGet(0.0f, 0.0f, 0.0f), VGet(WorldSettings::WorldRadius, 1.0f, WorldSettings::WorldRadius), PhysicsCollider::Fixed, 0);
    ModelRenderer* terrainModelComp = new ModelRenderer(terrain);
    terrainModelComp->SetModelHandle(m_resource.model.ground);
    
    // 見せかけの地形(背景)の生成
    for (int i = 0; i < 5; ++i)
    {
        for (int j = 0; j < 5; ++j)
        {
            if (i == 2 && j == 2)
            {
                continue;
            }

            Actor* act = new Actor(p_sceneManager->GetGame());
            Transform* tr = new Transform(act);

            tr->SetPosition(VGet((float)((i - 2) * 8000), WorldSettings::FloorHeight, (float)((j - 2) * 8000)));

            ModelRenderer* renderer = new ModelRenderer(act);
            renderer->SetModelHandle(m_resource.model.ground);
        }
    }

    // 音源の生成
    Actor* bgm = new Actor(p_sceneManager->GetGame());
    Sound* bgmComp = new Sound(bgm);
    bgmComp->PlayBGM(BGM::Tutorial_Battle);

    // 敵の生成
    int enemyInstanceCount = m_enemyLoader.GetInstanceCount();
    int deadEnemy = 0;
    for (short i = 0; i < enemyInstanceCount; i++)
    {
        // アクターの生成
        Actor* enemy_obj = new Actor(p_sceneManager->GetGame());
        enemy_obj->SetLayer(ActorLayer::Enemy);

        // Trasformの設定
        Transform* enemyTr = new Transform(enemy_obj);
        VECTOR pos = m_enemyLoader.m_enemyTransform[i].position;
        pos.y += WorldSettings::FloorHeight;
        enemyTr->SetPosition(pos);
        enemyTr->SetRotation(m_enemyLoader.m_enemyTransform[i].rotation);

        // モデルの設定
        ModelRenderer* enemyModel = new ModelRenderer(enemy_obj);
        enemyModel->SetModelHandle(m_resource.model.enemy[m_enemyLoader.m_enemyTransform[i].enemyID]);
        enemyModel->AddTextureMask(m_resource.tex.enemyBody[m_enemyLoader.m_enemyTransform[i].enemyID]);
        enemyModel->AddTextureMask(m_resource.tex.enemyEmi[m_enemyLoader.m_enemyTransform[i].enemyID]);

        // 敵の種類ごとに処理を分ける
        switch (m_enemyLoader.m_enemyTransform[i].enemyID)
        {
        case 0:
        {
            PhysicsCollider* pc = new PhysicsColliderCylinder(enemy_obj, VGet(0.0f, 0.0f, 0.0f), 300, 25, PhysicsCollider::Fixed, 1);
            pc->SetColliderRotate(VGet(0.0f, 0.0f, 90.0f));
            deadEnemy++;
        }
            break;

        case 1:
            enemyModel->SetScale(VGet(0.1f, 0.1f, 0.1f));
            new PhysicsColliderSphere(enemy_obj, VGet(0.0f, 0.0f, 0.0f), 30, PhysicsCollider::Fixed, 1);
            new Cannon(enemy_obj, 200, 20, m_resource.model.enemyBullet);
            new Sound(enemy_obj);
            break;

        default:
            break;
        }
    }

    // オブザーバの生成
    Actor* observer = new Actor(p_sceneManager->GetGame());
    new FightObserver(observer, 4, enemyInstanceCount - deadEnemy, this);
}

// 更新
void GameScene::Execute()
{

}

// 終了
SceneType GameScene::Terminate()
{
    // 仮
    return SceneType::TitleScene;
}