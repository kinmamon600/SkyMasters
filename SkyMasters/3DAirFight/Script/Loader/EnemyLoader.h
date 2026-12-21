#pragma once
#include"CSVLoader.h"
#include"EnemyData.h"
#include<vector>

enum class Scene
{
	GameScene,
	BossScene,
};

class EnemyLoader : public CSVLoader
{
public:
	EnemyLoader() {};

	bool StatusLoad();

	bool TransformLoad(Scene type);

	int GetTypeCount();
	int GetInstanceCount();

	std::vector<EnemyStatus> m_enemyStatus;
	std::vector<EnemyTransform> m_enemyTransform;
private:


	//EnemyStatus GetStatus(short id);

	//EnemyTransform GetTransform(short id);

};