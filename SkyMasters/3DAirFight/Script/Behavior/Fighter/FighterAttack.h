#ifndef _FIGHTERATTRACK_H
#define _FIGHTERATTRACK_H

// ライブラリ・ヘッダ
#include "DxLib.h"
#include <vector>

#include "Behavior/MonoBehavior.h"

#include "Behavior/BulletParameters.h"

/// <summary>
/// 自機の攻撃制御
/// </summary>
class FighterAttack : public MonoBehavior
{
public:
	// コンストラクタ
	FighterAttack(Actor* owner, BulletParameters normal_bp) : MonoBehavior(owner), m_normalBulletParams(normal_bp){}

	// デストラクタ
	~FighterAttack() override {}

	// 銃口座標の追加
	void AddMuzzle(VECTOR pos);

	// 攻撃の更新
	void UpdateAttack();
	
private:
	// 銃口位置
	std::vector<VECTOR> m_muzzlePositions;

	// 通常弾のパラメータ
	BulletParameters m_normalBulletParams;

	// 1秒間の発射間隔(msec)
	const unsigned int m_firingInterval = 250;

	// 前回発射したときの時間(msec)
	unsigned int m_fireTime = 0;

	// 通常攻撃
	void NormalAttack();
};

#endif