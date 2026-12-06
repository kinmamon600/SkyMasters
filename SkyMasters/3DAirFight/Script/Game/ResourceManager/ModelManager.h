#pragma once
#include <vector>

#include "../Game.h"
#include "../GameManager.h"
#include "../../Loader/EnemyLoader.h"

struct GameSceneModel
{
	int body;					 // ボディのハンドル
	int wing;					 // 翼のハンドル
	int diff;					 // ディフューザーのハンドル
	int skybox;					 // スカイボックスのハンドル
	int ground;					 // 地面のハンドル
	int beam;					 // ビームのハンドル
	int enemyBullet;			 // 敵の弾のハンドル
	std::vector<int> enemy;		 // 敵のハンドル
};

class ModelManager
{
public:
	ModelManager(Game* game);

	~ModelManager(){}

	// ゲームシーンのモデル読み込み
	GameSceneModel LoadGame();

	// ゲームシーンのモデル解放
	void ReleaseGame(GameSceneModel& model);
private:
	// ゲーム
	Game* p_game;

	GameManager* p_gameManager;

	EnemyLoader m_enemyLoader;
};