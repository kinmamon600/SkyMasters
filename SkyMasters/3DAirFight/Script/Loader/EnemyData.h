#pragma once
#include"DxLib.h"

struct EnemyStatus
{
	short id;
	float hp;
	short attack;
};

struct EnemyTransform
{
	short enemyID;		 // 敵の種類の判別用
	short instanceID;	 //	敵全体の連番
	VECTOR position;	 // 座標
	VECTOR rotation;	 // 回転
	VECTOR scale;		 // 大きさ
};

