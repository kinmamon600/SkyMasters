#pragma once
#include <vector>

#include "../Game.h"
#include "../GameManager.h"
#include "../../Loader/EnemyLoader.h"

struct GameSceneModel
{
	int body[4];				// ボディのハンドル
	int wing[4];				// 翼のハンドル
	int diff[4];				// ディフューザーのハンドル
	int skybox;					// スカイボックスのハンドル
	int ground;					// 地面のハンドル
	int beam;					// ビームのハンドル
	int enemyBullet;			// 敵の弾のハンドル
	std::vector<int> enemy;		// 敵のハンドル
};

struct BossSceneModel
{
	int body[4];				// ボディのハンドル
	int wing[4];				// 翼のハンドル
	int diff[4];				// ディフューザーのハンドル
	int skybox;					// スカイボックスのハンドル
	int ground;					// 地面のハンドル
	int beam;					// ビームのハンドル
	int enemyBullet;			// 敵の弾のハンドル
	std::vector<int> enemy;		// 敵のハンドル
};

class ModelManager
{
public:
	ModelManager(Game* game);

	~ModelManager(){}

	// ゲームシーンのモデル読み込み
	GameSceneModel LoadGame();

	// ボスシーンのモデル読み込み
	BossSceneModel LoadBoss();
private:
	// ゲーム
	Game* p_game;

	GameManager* p_gameManager;

	EnemyLoader m_enemyLoader;
};