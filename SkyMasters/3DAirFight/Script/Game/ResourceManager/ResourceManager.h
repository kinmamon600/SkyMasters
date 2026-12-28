#pragma once
#include "DxLib.h"
#include "../Game.h"
#include "ModelManager.h"
#include "TextureManager.h"

struct GameSceneResource
{
	GameSceneModel model;
	GameSceneTexture tex;
};

struct BossSceneResource
{
	BossSceneModel model;
	BossSceneTexture tex;
};

class ResourceManager
{
public:
	ResourceManager(Game* game);

	~ResourceManager(){}

	// ゲームシーンのリソース読み込み
	GameSceneResource GetGameSceneResource();

	// ボスシーンのリソース読み込み
	BossSceneResource GetBossSceneResource();
private:
	Game* p_game;

	ModelManager* m_modelMG;
	TextureManager* m_texMG;
};