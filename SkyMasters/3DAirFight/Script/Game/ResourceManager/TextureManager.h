#pragma once
#include <vector>

#include "../../Loader/EnemyLoader.h"
#include "../../Component/ModelRenderer.h"

struct GameSceneTexture
{
	int skybox;					 // スカイボックスのハンドル
	ModelRenderer::TextureMask dif;					 	 // ファイターの基礎テクスチャ
	ModelRenderer::TextureMask canopy;					 // ファイターのキャノピーのみ
	ModelRenderer::TextureMask emi;					 	 // ファイターのエミッシブ
	std::vector<ModelRenderer::TextureMask> enemyBody;   // 敵の基礎テクスチャー
	std::vector<ModelRenderer::TextureMask> enemyEmi;    // 敵のエミッシブ
};

struct BossSceneTexture
{
	int skybox;					 // スカイボックスのハンドル
	ModelRenderer::TextureMask dif;					 	 // ファイターの基礎テクスチャ
	ModelRenderer::TextureMask canopy;					 // ファイターのキャノピーのみ
	ModelRenderer::TextureMask emi;					 	 // ファイターのエミッシブ
	std::vector<ModelRenderer::TextureMask> enemyBody;   // 敵の基礎テクスチャー
	std::vector<ModelRenderer::TextureMask> enemyEmi;    // 敵のエミッシブ
};

class TextureManager
{
public:
	TextureManager(){}

	~TextureManager(){}
	
	// ゲームシーンのテクスチャ
	GameSceneTexture LoadGame();

	// ボスシーンのテクスチャ
	BossSceneTexture LoadBoss();
private:
	EnemyLoader m_enemyLoader;
};