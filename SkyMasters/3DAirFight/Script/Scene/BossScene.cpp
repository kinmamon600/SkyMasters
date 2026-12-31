#include<string>
#include"DxLib.h"

#include "BossScene.h"
#include "SceneManager.h"
#include "Game/Game.h"
#include "Game/SoundManager/SoundLilst.h"
#include "World/WorldSettings.h"
#include "Actor/ActorLayer.h"
#include "Behavior/FightObserver.h"
#include "Loader/FighterDataLoader.h"
#include "Input/InputManager.h"
#include "Component/SkyboxRenderer.h"
#include "Component/ModelRenderer.h"
#include "Component/Transform.h"
#include "Component/PhysicsColliderSphere.h"
#include "Component/PhysicsColliderBox.h"
#include "Component/PhysicsCollider.h"
#include "Component/Sound.h"
#include "Behavior/Fighter/Fighter.h"
#include "Behavior/Fighter/FighterAttack.h"
#include "Behavior/Fighter/FighterParts.h"
#include "Behavior/Fighter/FighterHPGauge.h"
#include "Behavior/Fighter/PlayerIconController.h"
#include "Behavior/BulletParameters.h"
#include "Behavior/Enemy/Cannon.h"
#include "Behavior/Enemy/Boss/Boss.h"
#include "Behavior/Enemy/Boss/BossParts.h";
#include "Behavior/Enemy/Boss/Armor.h";


// 読み込み
bool BossScene::Load()
{
    // CSV読み込み
    if (!m_enemyLoader.TransformLoad(Scene::BossScene)) return false;
    if (!m_enemyLoader.StatusLoad()) return false;
    if (!m_fighterLoader.LoadBody()) return false;
    if (!m_fighterLoader.LoadWing()) return false;
    if (!m_fighterLoader.LoadDiffuser()) return false;

    // 画像の読み込み
    m_reticle1ImgHandle = LoadGraph("../Sprites/UI_Reticle01.png");
    m_reticle2ImgHandle = LoadGraph("../Sprites/UI_Reticle02.png");
    m_lockOnIconImgHandle = LoadGraph("../Sprites/UI_LockOnIcon.png");
    m_hpGaugeImgHandle = LoadGraph("../Sprites/UI_PlayerHP.png");
    m_hpFrameImgHandle = LoadGraph("../Sprites/UI_PlayerHPFrame.png");

    for (unsigned short i = 0; i < p_gameManager->GetPlayerNum(); ++i)
    {
        m_playerIconImgHandles[i] = LoadGraph(("../Sprites/UI_P" + std::to_string(i + 1) + "Icon.png").c_str());
    }

    // 爆発エフェクト画像の読み込み
    m_explosionImgHandles.resize(54);
    LoadDivGraph("../Sprites/Effect_Explosion01.png", 54, 9, 8, 503, 508, &(m_explosionImgHandles.at(0)));

    m_resource = p_resourceManager->GetBossSceneResource();

    return true;
}

// 初期化
void BossScene::Initialize()
{
    // プレイヤーの生成
    std::vector<Actor*> p_players(p_gameManager->GetPlayerNum());

    BulletParameters player_bullet_params = {};
    player_bullet_params.damage = 25;
    player_bullet_params.modelHandle = m_resource.model.beam;
    player_bullet_params.acceleration = 200.0f;
    player_bullet_params.maxSpeed = 1100.0f;

    for (unsigned short i = 0; i < p_gameManager->GetPlayerNum(); ++i)
    {
        // HPゲージの生成
        FighterHPGauge* hp_gauge = new FighterHPGauge(new Actor(p_sceneManager->GetGame()), m_hpGaugeImgHandle, m_hpFrameImgHandle);

        // パーツのIDの取得
        FighterPartsID parts_ids = p_gameManager->GetFighterPartsID(i);

        p_players[i] = new Actor(p_sceneManager->GetGame());
        MATRIX mat = MGetIdent();
        mat.m[3][0] = (float)(20 * i);
        mat.m[3][1] = WorldSettings::FloorHeight + 150.0f;
        mat.m[3][2] = 0;
        Fighter* fighter = new Fighter(p_players[i], i + 1, mat, m_reticle1ImgHandle, m_reticle2ImgHandle, hp_gauge, m_explosionImgHandles);
        FighterAttack* fighter_atk = new FighterAttack(p_players[i], fighter->GetCameraActor(), player_bullet_params, m_lockOnIconImgHandle);

        ModelRenderer* body_mr = new ModelRenderer(p_players[i]);
        body_mr->SetModelHandle(m_resource.model.body[i]);
        body_mr->AddTextureMask(m_resource.tex.dif);
        body_mr->AddTextureMask(m_resource.tex.canopy);
        body_mr->AddTextureMask(m_resource.tex.emi);

        Transform* body_tr = p_players[i]->GetComponent<Transform>();

        // ウィング・ディフューザーのモデル設定
        BodyData body_data = m_fighterLoader.GetBody(parts_ids.bodyID);
        WingData wing_data = m_fighterLoader.GetWing(parts_ids.wingID);
        DiffuserData diff_data = m_fighterLoader.GetDiffuser(parts_ids.diffuserID);
        for (unsigned short j = 0; j < body_data.position.size(); ++j)
        {
            Actor* p_wing_obj = new Actor(p_sceneManager->GetGame());
            fighter->AddParts(p_wing_obj);
            new Transform(p_wing_obj);
            new FighterParts(p_wing_obj, body_tr, VGet(body_data.position.at(j).x, body_data.position.at(j).y, -body_data.position.at(j).z), body_data.rotation.at(j));
            ModelRenderer* wing_mr = new ModelRenderer(p_wing_obj);
            wing_mr->SetModelHandle(m_resource.model.wing[i]);
            wing_mr->AddTextureMask(m_resource.tex.dif);
            wing_mr->AddTextureMask(m_resource.tex.canopy);
            wing_mr->AddTextureMask(m_resource.tex.emi);

            for (unsigned short k = 0; k < wing_data.position.size(); ++k)
            {
                Actor* p_diff_obj = new Actor(p_sceneManager->GetGame());
                fighter->AddParts(p_diff_obj);
                new Transform(p_diff_obj);
                VECTOR diffuser_offset = VAdd(body_data.position.at(j), wing_data.position.at(k));
                new FighterParts(p_diff_obj, body_tr,
                    VGet(diffuser_offset.x, diffuser_offset.y, -diffuser_offset.z),
                    VAdd(body_data.rotation.at(j), wing_data.rotation.at(k)));
                ModelRenderer* diffuser_mr = new ModelRenderer(p_diff_obj);
                diffuser_mr->SetModelHandle(m_resource.model.diff[i]);
                diffuser_mr->AddTextureMask(m_resource.tex.dif);
                diffuser_mr->AddTextureMask(m_resource.tex.canopy);
                diffuser_mr->AddTextureMask(m_resource.tex.emi);

                for (unsigned short l = 0; l < diff_data.position.size(); ++l)
                {
                    fighter_atk->AddMuzzle(VAdd(diffuser_offset, diff_data.position.at(l)));
                }
            }
        }
    }

    // プレイヤーアイコンの設定
    for (unsigned short i = 0; i < p_gameManager->GetPlayerNum(); ++i)
    {
        if (p_gameManager->GetPlayerNum() == 1) { break; }

        Actor* cam_act = p_players.at(i)->GetComponent<Fighter>()->GetCameraActor();
        PlayerIconController* controller = new PlayerIconController(cam_act);

        for (unsigned short j = 0; j < p_gameManager->GetPlayerNum(); ++j)
        {
            if (i == j) { continue; }
            controller->AddOtherPlayer(p_players.at(j), m_playerIconImgHandles[j]);
        }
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

    // ボスの生成
    for (const auto& data : m_enemyLoader.m_enemyTransform)
    {
        // ボスじゃなかったらスキップ
        if(data.enemyID != 2)continue;

        // アクターの生成
        m_bossObj = std::make_unique<Actor>(p_sceneManager->GetGame());
        m_bossObj->SetLayer(ActorLayer::Enemy);

        // Trasformの設定
        m_bossTr = new Transform(m_bossObj.get());
        VECTOR pos = data.position;
        pos.y += WorldSettings::FloorHeight;
        pos.y += 5000;
        m_bossTr->SetPosition(pos);
        m_bossTr->SetRotation(data.rotation);

        // モデルの設定
        ModelRenderer* model = new ModelRenderer(m_bossObj.get());
        model->SetModelHandle(m_resource.model.enemy[data.enemyID]);
        model->AddTextureMask(m_resource.tex.enemyEmi[data.enemyID]);
        model->AddTextureMask(m_resource.tex.enemyBody[data.enemyID]);

        // その他の設定
        model->SetScale(VGet(1.0f, 1.0f, 1.0f));
        m_boss = new Boss(m_bossObj.get(), 1000, 0, p_players);
    }

    // 敵の生成
    int enemyInstanceCount = m_enemyLoader.GetInstanceCount();
    int deadEnemy = 0;
    for (const auto& data : m_enemyLoader.m_enemyTransform)
    {
        // ボスは別で生成するのでスキップ
        if (data.enemyID == 2) continue;

        // アクターの生成
        Actor* enemy_obj = new Actor(p_sceneManager->GetGame());
        enemy_obj->SetLayer(ActorLayer::Enemy);

        // Trasformの設定
        Transform* enemyTr = new Transform(enemy_obj);
        VECTOR pos = data.position;
        pos.z = -pos.z;
        pos = VScale(pos, 1.0f / WorldSettings::WorldScale);
        //enemyTr->SetPosition(pos);
        //enemyTr->SetRotation(data.rotation);

        // モデルの設定
        ModelRenderer* enemyModel = new ModelRenderer(enemy_obj);
        enemyModel->SetModelHandle(m_resource.model.enemy[data.enemyID]);
        enemyModel->AddTextureMask(m_resource.tex.enemyBody[data.enemyID]);
        enemyModel->AddTextureMask(m_resource.tex.enemyEmi[data.enemyID]);

        // 敵全体の処理
        enemyModel->SetScale(VGet(1.0f, 1.0f, 1.0f));
        new Sound(enemy_obj);

        // 敵の種類ごとに処理を分ける
        switch (data.enemyID)
        {
        case 1:  // Cannon
        {
            new BossParts(enemy_obj, m_bossTr, pos, data.rotation, data.scale);
            new PhysicsColliderSphere(enemy_obj, VGet(0.0f, 0.0f, 0.0f), 30.0f, PhysicsCollider::Fixed, 1.0f);
            BulletParameters cannon_params = {};
            cannon_params.modelHandle = m_resource.model.enemyBullet;
            cannon_params.damage = m_enemyLoader.m_enemyStatus[1].attack;
            new Cannon(enemy_obj, m_enemyLoader.m_enemyStatus[1].hp, cannon_params);
        }
            break;

        case 3:  // Armar
        {
            new BossParts(enemy_obj, m_bossTr, pos, data.rotation, data.scale);
            new PhysicsColliderSphere(enemy_obj, VGet(0.0f, 0.0f, 0.0f), 30.0f, PhysicsCollider::Fixed, 1.0f);
            new Armor(enemy_obj, m_enemyLoader.m_enemyStatus[3].hp, m_enemyLoader.m_enemyStatus[3].attack, m_boss);
        }
            break;

        case 4:  // LowerArmar
        {
            new BossParts(enemy_obj, m_bossTr, pos, data.rotation, data.scale);
            new PhysicsColliderSphere(enemy_obj, VGet(0.0f, 0.0f, 0.0f), 30.0f, PhysicsCollider::Fixed, 1.0f);
            new Armor(enemy_obj, m_enemyLoader.m_enemyStatus[4].hp, m_enemyLoader.m_enemyStatus[4].attack, m_boss);
        }
            break;

        case 5:  // Launcher
        {
            new BossParts(enemy_obj, m_bossTr, pos, data.rotation, data.scale);
            new PhysicsColliderSphere(enemy_obj, VGet(0.0f, 0.0f, 0.0f), 30.0f, PhysicsCollider::Fixed, 1.0f);
            BulletParameters launcher_params = {};
            launcher_params.modelHandle = m_resource.model.enemyBullet;
            launcher_params.damage = m_enemyLoader.m_enemyStatus[5].attack;
            launcher_params.bulletType = BulletType::Homing;
            Cannon* launcher = new Cannon(enemy_obj, m_enemyLoader.m_enemyStatus[5].hp, launcher_params);
            launcher->SetCt(1.2f);
        }
            break;

        case 6:  // DualCannon
        {
            enemyModel->SetScale(VGet(10.0f, 10.0f, 10.0f));
            new BossParts(enemy_obj, m_bossTr, pos, data.rotation, data.scale);
            new PhysicsColliderSphere(enemy_obj, VGet(0.0f, 0.0f, 0.0f), 30.0f, PhysicsCollider::Fixed, 1.0f);
            BulletParameters dual_params = {};
            dual_params.modelHandle = m_resource.model.enemyBullet;
            dual_params.damage = m_enemyLoader.m_enemyStatus[6].attack;
            Cannon* dual = new Cannon(enemy_obj, m_enemyLoader.m_enemyStatus[6].hp, dual_params);
            dual->SetCt(0.3f);
        }
            break;

        case 7:  // TripleCannonv
        {
            enemyModel->SetScale(VGet(10.0f, 10.0f, 10.0f));
            new BossParts(enemy_obj, m_bossTr, pos, data.rotation, data.scale);
            new PhysicsColliderSphere(enemy_obj, VGet(0.0f, 0.0f, 0.0f), 30.0f, PhysicsCollider::Fixed, 1.0f);
            BulletParameters triple_params = {};
            triple_params.modelHandle = m_resource.model.enemyBullet;
            triple_params.damage = m_enemyLoader.m_enemyStatus[7].attack;
            Cannon* triple = new Cannon(enemy_obj, m_enemyLoader.m_enemyStatus[7].hp, triple_params);
            triple->SetCt(0.2f);
        }
            break;

        default:
            break;
        }
    }

    // オブザーバの生成
    Actor* observer = new Actor(p_sceneManager->GetGame());
    new FightObserver(observer, p_gameManager->GetPlayerNum(), enemyInstanceCount - deadEnemy, this, p_gameManager);
}

// 更新
void BossScene::Execute()
{

}

// 終了
SceneType BossScene::Terminate()
{
    // 画像ハンドルの削除
    DeleteGraph(m_reticle1ImgHandle);
    DeleteGraph(m_reticle2ImgHandle);
    DeleteGraph(m_lockOnIconImgHandle);
    DeleteGraph(m_hpGaugeImgHandle);
    DeleteGraph(m_hpFrameImgHandle);

    for (unsigned short i = 0; i < PLAYER_NUM_MAX; ++i)
    {
        DeleteGraph(m_playerIconImgHandles[i]);
    }

    // 入力モードをメニューに変更
    InputManager* inputM = p_sceneManager->GetGame()->GetInputManager();
    inputM->SetInputMode(InputManager::InputMode::Menu);

    return SceneType::ResultScene;
}