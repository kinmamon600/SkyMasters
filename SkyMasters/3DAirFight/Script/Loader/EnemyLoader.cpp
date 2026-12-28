#include"LoaderBase.h"
#include"EnemyLoader.h"

#include "DxLib.h"
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <fstream>
#include <iostream>

bool EnemyLoader::StatusLoad()
{
	std::ifstream ifs("../CSV/EnemyStatus.csv");
	if (!ifs.is_open())
	{
		// 読み込み失敗
		return false;
	}

	std::string line;
	// ファイルの終端まで
	while (std::getline(ifs, line))
	{
		std::stringstream SS(line);
		std::string token;

		EnemyStatus enemyStatus;

		// 判別番号
		std::getline(SS, token, ',');
		short id = StringToInt(token);

		// 体力
		std::getline(SS, token, ',');
		enemyStatus.hp = StringToFloat(token);

		// 攻撃力
		std::getline(SS, token, ',');
		enemyStatus.attack = StringToInt(token);

		m_enemyStatus.push_back(enemyStatus);
	}

	// ファイルを閉じる（デストラクタでも自動的に閉じられる）
	ifs.close();

}

bool EnemyLoader::TransformLoad(Scene type)
{
	std::string stageName;
	switch (type)
	{
	case Scene::GameScene:
		stageName = "GameScene";
		break;
	case Scene::BossScene:
		stageName = "BossScene";
		break;
	}

	std::ifstream ifs("../CSV/EnemysTransform_" + stageName + ".csv");
	if (!ifs.is_open())
	{
		// 読み込み失敗
		return false;
	}
	std::string line;
	// ファイルの終端まで
	while (std::getline(ifs, line))
	{
		if (line.compare(0, 3, "\xEF\xBB\xBF") == 0)
		{
			line.erase(0, 3);
		}

		std::stringstream trSS(line);
		std::string tokenTr;

		EnemyTransform enemyTrans;

		// 敵種類判別
		std::getline(trSS, tokenTr, ',');
		enemyTrans.enemyID = StringToInt(tokenTr);

		// 敵個体判別
		std::getline(trSS, tokenTr, ',');
		enemyTrans.instanceID = StringToInt(tokenTr);

		// PosX
		std::getline(trSS, tokenTr, ',');
		enemyTrans.position.x = StringToFloat(tokenTr);

		// PosY
		std::getline(trSS, tokenTr, ',');
		enemyTrans.position.y = StringToFloat(tokenTr);

		// PosZ
		std::getline(trSS, tokenTr, ',');
		enemyTrans.position.z = StringToFloat(tokenTr);

		// RoteX
		std::getline(trSS, tokenTr, ',');
		enemyTrans.rotation.x = StringToFloat(tokenTr);

		// RoteY
		std::getline(trSS, tokenTr, ',');
		enemyTrans.rotation.y = StringToFloat(tokenTr);

		// RoteZ
		std::getline(trSS, tokenTr, ',');
		enemyTrans.rotation.z = StringToFloat(tokenTr);

		// ScaleX
		std::getline(trSS, tokenTr, ',');
		enemyTrans.scale.x = StringToFloat(tokenTr);

		// ScaleY
		std::getline(trSS, tokenTr, ',');
		enemyTrans.scale.y = StringToFloat(tokenTr);

		// ScaleZ
		std::getline(trSS, tokenTr, ',');
		enemyTrans.scale.z = StringToFloat(tokenTr);

		m_enemyTransform.push_back(enemyTrans);

	}

	// ファイルを閉じる（デストラクタでも自動的に閉じられる）
	ifs.close();

	return true;
}

int EnemyLoader::GetTypeCount()
{
	return m_enemyStatus.size();
}

int EnemyLoader::GetInstanceCount()
{
	return m_enemyTransform.size();
}

//EnemyStatus EnemyLoader::GetStatus(short id){}

//EnemyTransform EnemyLoader::GetTransform(short id){}