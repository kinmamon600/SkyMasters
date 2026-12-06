#pragma once
#include <vector>

#include "../../Loader/EnemyLoader.h"
#include "../../Component/ModelRenderer.h"

struct GameSceneTexture
{
	int skybox;					 // スカイボックスのハンドル
	ModelRenderer::TextureMask dif;					 	 // 
	ModelRenderer::TextureMask canopy;					 // 
	ModelRenderer::TextureMask emi;					 	 // 
	std::vector<ModelRenderer::TextureMask> enemyBody;   // 
	std::vector<ModelRenderer::TextureMask> enemyEmi;    // 
};

class TextureManager
{
public:
	TextureManager(){}

	~TextureManager(){}
	
	// ゲームシーンのテクスチャ読み込み
	GameSceneTexture LoadGame();

	// ゲームシーンのテクスチャ解放
	void ReleaseGame(GameSceneTexture& tex);
private:
	EnemyLoader m_enemyLoader;