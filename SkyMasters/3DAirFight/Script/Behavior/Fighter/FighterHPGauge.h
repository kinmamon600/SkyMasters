#ifndef _FIGHTERHPGAUGE_H
#define _FIGHTERHPGAUGE_H

// ライブラリ・ヘッダ
#include "Behavior/MonoBehavior.h"

// 前方宣言
class Actor;

/// <summary>
/// 自機(プレイヤー)のHPゲージ制御
/// </summary>
class FighterHPGauge : public MonoBehavior
{
public:
	// コンストラクタ
	FighterHPGauge(Actor* owner, int gauge_handle, int frame_handle);

	// デストラクタ
	~FighterHPGauge() {};

	// 位置設定
	void SetPosition(VECTOR pos);

	// HPゲージの更新
	void UpdateHPGauge(float ratio);

private:
	// オフセット座標
	const VECTOR m_offsetPosition = VGet(230.0f, -35.0f, 0.0f);

	// フレームのアクター
	Actor* p_flameActor;

	// HPゲージのデフォルトX座標
	unsigned short m_gaugeDefaultX = 0;

	// HPゲージ画像の横幅
	int m_gaugeImgWidth;
};

#endif