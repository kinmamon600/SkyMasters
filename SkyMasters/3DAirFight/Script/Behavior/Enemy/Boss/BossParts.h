#pragma once

// ライブラリ・ヘッダ
#include "Behavior/MonoBehavior.h"

// 前方宣言
class Actor;
class Transform;

/// <summary>
/// 自機のパーツ管理クラス
/// </summary>
class BossParts : public MonoBehavior
{
public:
	// コンストラクタ
	BossParts(Actor* owner, Transform* tr, VECTOR pos, VECTOR rote)
		: MonoBehavior(owner), p_bossTr(tr), m_localPosition(pos), m_localRotate(rote) {
	}

	// デストラクタ
	~BossParts() {}

	// 更新
	void Update() override;

private:
	// ボス(親パーツ)のトランスフォーム
	Transform* p_bossTr;

	// ローカル座標
	VECTOR m_localPosition;

	// ローカル回転
	VECTOR m_localRotate;
};
