#ifndef _BILLBOARDEFFECT_H
#define _BILLBOARDEFFECT_H

// ライブラリ・ヘッダ
#include <vector>

#include "Billboard.h"
#include "Screen/Screen.h"

/// <summary>
/// ビルボードによるスプライトアニメーションエフェクト
/// 最後のステップ終了後に破棄される
/// </summary>
class BillboardEffect : public Billboard
{
public:
	// コンストラクタ
	BillboardEffect(Actor* owner, VECTOR pos, std::vector<int>& handles);

	// デストラクタ
	~BillboardEffect(){}

	// 更新
	void Update() override;

	// 1ステップの時間設定
	void SetStepTime(unsigned int ms);

private:
	// 画像ハンドル配列
	std::vector<int>& m_graphHandles;

	// アニメーションステップ
	unsigned int m_animationStep = 0;

	// 1ステップの時間(msec)
	unsigned int m_stepTime = (int)(Screen::OneFrameTime_ms);

	// 基準の時間
	unsigned int m_standardTime;
};

#endif