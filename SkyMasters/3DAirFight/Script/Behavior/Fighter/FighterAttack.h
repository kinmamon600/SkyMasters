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
	FighterAttack(Actor* owner, Actor* cam_act, BulletParameters normal_bp, int lock_handle);

	// デストラクタ
	~FighterAttack() override {}

	// 銃口座標の追加
	void AddMuzzle(VECTOR pos);

	// 攻撃の更新
	void UpdateAttack();
	
private:
	// ロックオンしている敵
	struct LockedOnEnemy
	{
		Actor* actor = nullptr;	// アクター
		bool isFound = false;	// 見つかったか
	};

	// カメラのアクター
	Actor* p_cameraActor;

	// 銃口位置
	std::vector<VECTOR> m_muzzlePositions;

	// 通常弾のパラメータ
	BulletParameters m_normalBulletParams;

	// 1秒間の発射間隔(msec)
	const unsigned int m_firingInterval = 250;

	// 前回発射したときの時間(msec)
	unsigned int m_fireTime = 0;

	// ロックオンアイコンのアクター
	Actor* p_lockOnIcon;

	// ロックオンしている敵の配列
	std::vector<LockedOnEnemy> m_lockedOnEnemies;

	// ロックオン可能範囲スケール
	float m_lockOnAreaScale = 0.6f;

	// 通常攻撃
	void NormalAttack();

	// ロックオン
	void LockOn();

	// ロックオンアイコンの更新
	void UpdateLockOnIcon();

	// ロックオン対象の変更
	void ChangeLockOnTarget();
};

#endif