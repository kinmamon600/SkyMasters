#pragma once

// ライブラリ・ヘッダ
#include <memory>
#include "EnemyBase.h"

#include "Behavior/BulletParameters.h"


/// <summary>
/// 敵 : 砲台
/// </summary>
class Cannon : public EnemyBase
{
public:
	// コンストラクタ
	Cannon(Actor* owner, int hp, BulletParameters bullet_params);

	// デストラクタ
	~Cannon() override;

	// プレイヤーを検知したときに呼ばれる
	void DetectPlayer(Actor* p_player);

	// クールタイムのセット
	void SetCt(float ct);

private:
	// 検知範囲
	float m_detectionRadius = 1000.0f;

	// 自身のディテクター
	Actor* p_detector;

	// クールタイム
	float m_ct = 0.6f;

	// クールタイムのカウント開始時間
	float m_countStartTime;

	// 弾速
	float m_projectileSpeed = 800.0f;

	// 自身が撃つ弾のパラメータ
	BulletParameters m_bulletParams;

	// 攻撃
	void Attack(Actor* target);

	// 通常弾の生成
	void CreateNormalBullet(VECTOR vec,VECTOR pos);

	// 追尾弾の生成
	void CreateHomingBullet(VECTOR vec, VECTOR pos, Actor* target);
};
