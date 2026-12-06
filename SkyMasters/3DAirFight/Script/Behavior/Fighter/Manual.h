#ifndef _MANUAL_H
#define _MANUAL_H

// ライブラリ・ヘッダ
#include "FighterController.h"

/// <summary>
/// 自機のマニュアル操作クラス
/// </summary>
class Manual : public FighterController
{
public:
	// コンストラクタ
	Manual(){}

	// デストラクタ
	~Manual(){}

	// 処理の開始
	void Enter(Actor* p_fighter, Actor* p_camera) override;

	// 更新
	void Update(Actor* p_fighter, Actor* p_camera) override;

	// 処理の終了
	void Exit(Actor* p_fighter, Actor* p_camera) override;

private:
	// ターンの向きを取得
	short GetTurnDirection(float y);
};

#endif