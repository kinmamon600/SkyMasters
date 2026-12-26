#ifndef _LOCKONICON_H
#define _LOCKONICON_H

// ライブラリ・ヘッダ
#include "Behavior/MonoBehavior.h"

// 前方宣言
class Actor;

/// <summary>
/// 自機の制御クラス
/// </summary>
class LockOnIcon : public MonoBehavior
{
public:
	// コンストラクタ
	LockOnIcon(Actor* owner, int icon_handle, VECTOR pos);

	// デストラクタ
	~LockOnIcon() {};

	// 更新
	void Update() override;

	// ターゲット座標の設定
	void SetTarget(VECTOR& target);

	// 表示状態の変更
	void ChangeDisp(bool disp);

private:
	// ターゲット座標
	VECTOR m_targetPos = VGet(0.0f, 0.0f, 0.0f);

	// アイコン画像のスケール
	VECTOR m_iconScale = VGet(0.05f, 0.05f, 0.05f);
};

#endif