#ifndef _FIGHTER_H
#define _FIGHTER_H

// ライブラリ・ヘッダ
#include <memory>

#include "../MonoBehavior.h"

// 前方宣言
class FighterData;

/// <summary>
/// 自機の制御クラス
/// </summary>
class Fighter : public MonoBehavior
{
public:
	// コンストラクタ
	Fighter(Actor* owner, unsigned short pl_num, MATRIX mat, FighterData* body_data, FighterData* wing_data, FighterData* diffuser_data);

	// デストラクタ
	~Fighter() {}

	// 初期化
	void Initialize();

	// 更新
	void Update() override;

	// 当たり判定
	void IsContact(Actor* other) override;

	// 通知を受け取る
	void OnNotify(EventList event) override;

	// ステートの設定
	void SetState(std::unique_ptr<FighterController> state);

private:
	// プレイヤー番号
	unsigned short m_playerNum = 1;

	// ヒットポイント
	int m_hp = 1000;

	// 死んでいるか
	bool m_dead = false;

	// 現在のステート
	std::unique_ptr<FighterController> p_myState = {};

	// 通常攻撃弾のモデルハンドル
	int m_beamModelHandle = -1;

	// 自身を映すカメラ
	Actor* p_myCamera;

	// レティクル
	Actor* p_myReticle1;
	Actor* p_myReticle2;
	
	// 死ぬ
	void Dead();
};

#endif