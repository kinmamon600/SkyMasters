#include "DxLib.h"
#include <string>

#include "ModelManager.h"


ModelManager::ModelManager(Game* game) 
    :p_game(game) 
{ 
    p_gameManager = p_game->GetGameManager(); 
}

// ゲームシーンのモデル読み込み
GameSceneModel ModelManager::LoadGame() 
{
    GameSceneModel model;

    for (unsigned short i = 0; i < p_gameManager->GetPlayerNum(); ++i)
    {
        FighterPartsID fpID = p_gameManager->GetFighterPartsID(i);

        // ボディ
        std::string bodyModel = "../3DModel/BodyParts" + std::to_string(fpID.bodyID) + ".mv1";
        model.body[i] = MV1LoadModel(bodyModel.c_str());

        // 翼
        std::string wingModel = "../3DModel/WingParts" + std::to_string(fpID.wingID) + ".mv1";
        model.wing[i] = MV1LoadModel(wingModel.c_str());

        // ディフューザー
        std::string diffuserModel = "../3DModel/DiffuserParts" + std::to_string(fpID.diffuserID) + ".mv1";
        model.diff[i] = MV1LoadModel(diffuserModel.c_str());
    }

    // スカイボックス
    model.skybox = MV1LoadModel("../3DModel/SkyBox/SkyBox.mv1");

    // 地面
    model.ground = MV1LoadModel("../3DModel/Ground.mv1");

    // ビーム
    model.beam = MV1LoadModel("../3DModel/Fighter_Bullet.mv1");

    // 敵の弾
    model.enemyBullet = MV1LoadModel("../3DModel/Enemy/Bullet/EnemyBullet_0.mv1");

    // CSV読み込み
    m_enemyLoader.StatusLoad();
    int enemyTypeCount = m_enemyLoader.GetTypeCount();
    model.enemy.resize(enemyTypeCount);
    for (short i = 0; i < enemyTypeCount; i++)
    {
        std::string enemyModelHandle = "../3DModel/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + ".mv1";

        model.enemy[i] = MV1LoadModel(enemyModelHandle.c_str());
    }

    return model;
}

// ボスシーンのモデル読み込み
BossSceneModel ModelManager::LoadBoss()
{
    BossSceneModel model;

    for (unsigned short i = 0; i < p_gameManager->GetPlayerNum(); ++i)
    {
        FighterPartsID fpID = p_gameManager->GetFighterPartsID(i);

        // ボディ
        std::string bodyModel = "../3DModel/BodyParts" + std::to_string(fpID.bodyID) + ".mv1";
        model.body[i] = MV1LoadModel(bodyModel.c_str());

        // 翼
        std::string wingModel = "../3DModel/WingParts" + std::to_string(fpID.wingID) + ".mv1";
        model.wing[i] = MV1LoadModel(wingModel.c_str());

        // ディフューザー
        std::string diffuserModel = "../3DModel/DiffuserParts" + std::to_string(fpID.diffuserID) + ".mv1";
        model.diff[i] = MV1LoadModel(diffuserModel.c_str());
    }

    // スカイボックス
    model.skybox = MV1LoadModel("../3DModel/SkyBox/SkyBox.mv1");

    // 地面
    model.ground = MV1LoadModel("../3DModel/Ground.mv1");

    // ビーム
    model.beam = MV1LoadModel("../3DModel/Fighter_Bullet.mv1");

    // 敵の弾
    model.enemyBullet = MV1LoadModel("../3DModel/Enemy/Bullet/EnemyBullet_0.mv1");

    // CSV読み込み
    m_enemyLoader.StatusLoad();
    int enemyTypeCount = m_enemyLoader.GetTypeCount();
    model.enemy.resize(enemyTypeCount);
    for (short i = 0; i < enemyTypeCount; i++)
    {
        std::string enemyModelHandle = "../3DModel/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + ".mv1";

        model.enemy[i] = MV1LoadModel(enemyModelHandle.c_str());
    }

    return model;
}