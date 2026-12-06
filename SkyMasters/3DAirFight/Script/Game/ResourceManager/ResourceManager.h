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

class ResourceManager
{
public:
	ResourceManager(Game* game);

	~ResourceManager(){}

	// ゲームシーンのリソース読み込み
	GameSceneResource GetGameSceneResource();

	void ReleaseGameResource();
private:
	Game* p_game;

	ModelManager* m_modelMG;
	TextureManager* m_texMG;
};