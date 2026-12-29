#ifndef _PLAYERICONCONTROLLER_H
#define _PLAYERICONCONTROLLER_H

// ライブラリ・ヘッダ
#include <vector>

#include "Behavior/MonoBehavior.h"

// 前方宣言
class Actor;

/// <summary>
/// 他プレイヤーのアイコン表示制御
/// </summary>
class PlayerIconController : public MonoBehavior
{
public:
	// コンストラクタ
	PlayerIconController(Actor* owner) : MonoBehavior(owner) {}

	// デストラクタ
	~PlayerIconController() {}

	// 更新
	void Update() override;

	// 他プレイヤーの追加
	void AddOtherPlayer(Actor* actor, int img_handle);

	// 全アイコンの表示設定
	void SetDisp(bool disp);

private:
	// 表示可否
	bool m_isDisp = true;

	// 他プレイヤーのアクター
	std::vector<Actor*> p_otherPlayerActors = {};

	// アイコンのアクター
	std::vector<Actor*> p_icons = {};

	// アイコンのY方向オフセット
	float m_iconOffsetY = -10.0f;

	// 画面内判定のオフセット
	const unsigned short m_areaMinX = 25;
	const unsigned short m_areaMinY = 40;
	const unsigned short m_areaMaxX = 25;
	const unsigned short m_areaMaxY = 20;
};

#endif