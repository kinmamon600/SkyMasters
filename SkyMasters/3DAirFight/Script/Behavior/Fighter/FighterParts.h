#ifndef _FIGHTERPARTS_H
#define _FIGHTERPARTS_H

// ライブラリ・ヘッダ
#include "Behavior/MonoBehavior.h"

// 前方宣言
class Actor;
class Transform;

/// <summary>
/// 自機のパーツ管理クラス
/// </summary>
class FighterParts : public MonoBehavior
{
public:
	// コンストラクタ
	FighterParts(Actor* owner, Transform* tr, VECTOR pos, VECTOR rote)
		: MonoBehavior(owner), p_bodyTr(tr), m_localPosition(pos), m_localRotate(rote){}

	// デストラクタ
	~FighterParts(){}

	// 更新
	void Update() override;

private:
	// ボディ(親パーツ)のトランスフォーム
	Transform* p_bodyTr;

	// ローカル座標
	VECTOR m_localPosition;

	// ローカル回転
	VECTOR m_localRotate;
};

#endif