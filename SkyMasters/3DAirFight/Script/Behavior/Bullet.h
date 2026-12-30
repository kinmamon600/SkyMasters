#ifndef _BULLET_H
#define _BULLET_H

// ライブラリ・ヘッダ
#include "MonoBehavior.h"
#include "Behavior/BulletParameters.h"

// 前方宣言
class Actor;

/// <summary>
/// 弾の共通ビヘイビア
/// そのままでも継承しても
/// </summary>
class Bullet : public MonoBehavior
{
public:
	// コンストラクタ
	Bullet(Actor* owner, BulletParameters params);

	// デストラクタ
	~Bullet() {}

	// 更新
	void Update() override;

	// 当たり判定
	void IsContact(Actor* other) override;

	// パラメータの取得
	BulletParameters GetParams() const;

	// ダメージの取得
	float GetDamage() const;

protected:
	// 弾のパラメータ
	BulletParameters m_params = {};

	// 速度の更新（派生クラスでオーバーライド）
	virtual void UpdateVelocity() {}
};

#endif