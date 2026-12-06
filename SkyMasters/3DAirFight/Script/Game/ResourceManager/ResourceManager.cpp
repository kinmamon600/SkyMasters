#include "ResourceManager.h"

ResourceManager::ResourceManager(Game* game)
	:p_game(game)
{
	m_modelMG = new ModelManager(game);
	m_texMG = new TextureManager;
}

GameSceneResource ResourceManager::GetGameSceneResource()
{
	GameSceneResource resource;

	resource.model = m_modelMG->LoadGame();
	resource.tex = m_texMG->LoadGame();

	return resource;
}

void ResourceManager::ReleaseGameResource()
{
	m_modelMG->ReleaseGame();
	m_texMG->ReleaseGame();
}