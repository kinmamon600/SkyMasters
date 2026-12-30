#ifndef _BULLETPARAMETERS_H
#define _BULLETPARAMETERS_H

// ライブラリ・ヘッダ
#include "DxLib.h"

// 弾の種類
enum BulletType
{
	Normal,
	Homing,
};

// 弾のパラメーター
struct BulletParameters
{
	int modelHandle = -1;						// 3Dモデルのハンドル

	float damage = 1.0f;						// ダメージ量

	VECTOR velocity = VGet(0.0f, 0.0f, -1.0f);	// 最初の速度
	float maxSpeed = 2.0f;						// 最高速度
	float acceleration = 1.0f;					// 加速度

	BulletType bulletType = BulletType::Normal; //弾の種類
};

#endif