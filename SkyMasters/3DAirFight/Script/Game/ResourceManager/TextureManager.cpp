#include "DxLib.h"

#include "TextureManager.h"

// ゲームシーンのテクスチャの読み込み
GameSceneTexture TextureManager::LoadGame()
{
	GameSceneTexture tex;

    tex.skybox = LoadGraph("../3DModel/SkyBox/SkyTx.png");

    // 機体のテクスチャマスク設定
    int dif_tx = LoadGraph("../Texture/FighterTextureCo.png");
    int canopy_tx = LoadGraph("../Texture/FighterTextureCanopy.png");
    int emi_tx = LoadGraph("../Texture/FighterTextureEm.png");
    tex.dif = { dif_tx,
        GetColorF(0.4f, 0.4f, 0.4f, 1.0f),
        GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
        GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
        GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
        64.0f };
    tex.canopy = { canopy_tx,
        GetColorF(0.588f, 0.588f, 0.588f, 1.0f),
        GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
        GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
        GetColorF(0.275f, 0.314f, 0.431f, 1.0f),
        100.0f };
    tex.emi = { emi_tx,
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        0.0f };

    // 敵の種類分のテクスチャ読み込み
    m_enemyLoader.StatusLoad();
    int enemyTypeCount = m_enemyLoader.GetTypeCount();
    tex.enemyBody.resize(enemyTypeCount);
    tex.enemyEmi.resize(enemyTypeCount);
    for (short i = 0; i < enemyTypeCount; i++)
    {
        std::string difEnemy = "../Texture/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + "_Diffuse.png";
        int difEnemy_tx = LoadGraph(difEnemy.c_str());
        std::string emiEnemy = "../Texture/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + "_Emissive.png";
        int emiEnemy_tx = LoadGraph(emiEnemy.c_str());
        tex.enemyBody[i] = { difEnemy_tx,
           GetColorF(0.4f, 0.4f, 0.4f, 1.0f),
           GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
           GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
           GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
           64.0f };
        tex.enemyEmi[i] = { emiEnemy_tx,
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            0.0f };
    }

    return tex;
}

// ボスシーンのテクスチャ
BossSceneTexture TextureManager::LoadBoss()
{
    BossSceneTexture tex;

    tex.skybox = LoadGraph("../3DModel/SkyBox/SkyTx.png");

    // 機体のテクスチャマスク設定
    int dif_tx = LoadGraph("../Texture/FighterTextureCo.png");
    int canopy_tx = LoadGraph("../Texture/FighterTextureCanopy.png");
    int emi_tx = LoadGraph("../Texture/FighterTextureEm.png");
    tex.dif = { dif_tx,
        GetColorF(0.4f, 0.4f, 0.4f, 1.0f),
        GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
        GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
        GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
        64.0f };
    tex.canopy = { canopy_tx,
        GetColorF(0.588f, 0.588f, 0.588f, 1.0f),
        GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
        GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
        GetColorF(0.275f, 0.314f, 0.431f, 1.0f),
        100.0f };
    tex.emi = { emi_tx,
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        0.0f };

    // 敵の種類分のテクスチャ読み込み
    m_enemyLoader.StatusLoad();
    int enemyTypeCount = m_enemyLoader.GetTypeCount();
    tex.enemyBody.resize(enemyTypeCount);
    tex.enemyEmi.resize(enemyTypeCount);
    for (short i = 0; i < enemyTypeCount; i++)
    {
        std::string difEnemy = "../Texture/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + "_Diffuse.png";
        int difEnemy_tx = LoadGraph(difEnemy.c_str());
        std::string emiEnemy = "../Texture/Enemy/Enemy_" + std::to_string(i) + "/Enemy_" + std::to_string(i) + "_Emissive.png";
        int emiEnemy_tx = LoadGraph(emiEnemy.c_str());
        tex.enemyBody[i] = { difEnemy_tx,
           GetColorF(0.4f, 0.4f, 0.4f, 1.0f),
           GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
           GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
           GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
           64.0f };
        tex.enemyEmi[i] = { emiEnemy_tx,
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
            GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
            0.0f };
    }

    return tex;
}