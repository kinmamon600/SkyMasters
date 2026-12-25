#ifndef _FIGHTER_H
#define _FIGHTER_H

// ライブラリ・ヘッダ
#include <memory>
#include <vector>

#include "Behavior/MonoBehavior.h"
#include "Behavior/Fighter/FighterController.h"

#include "Behavior/BulletParameters.h"

// 前方宣言
class FighterData;

/// <summary>
/// 自機の制御クラス
/// </summary>
class Fighter : public MonoBehavior
{
public:
	// コンストラクタ
	Fighter(Actor* owner, unsigned short pl_num, MATRIX mat, int reticle_grph, int hpg_grph);

	// デストラクタ
	~Fighter() override {};

	// 更新
	void Update() override;

	// 当たり判定
	void IsContact(Actor* other) override;

	// 通知を受け取る
	void OnNotify(EventList event) override;

	// ステートの設定
	void SetState(std::unique_ptr<FighterController> state);

	// パーツの追加
	void AddParts(Actor* parts);

	// カメラアクターの取得
	Actor* GetCameraActor() const;

	// 復活座標の設定
	void SetRevivalPosition(VECTOR pos);

	// 復活
	void Revival();

	// 死んでいるかの状態取得
	bool GetDead() const;

private:
	// プレイヤー番号
	unsigned short m_playerNum;

	// ヒットポイント
	int m_hp = 1000;

	// ヒットポイントの最大値
	int m_hpMax = 1000;

	// 死んでいるか
	bool m_dead = false;

	// 復活座標
	VECTOR m_revivalPosition = VGet(0.0f, 0.0f, 0.0f);

	// 現在のステート
	std::unique_ptr<FighterController> p_myState = nullptr;

	// 通常攻撃弾のモデルハンドル
	int m_beamModelHandle = -1;

	// 自身を映すカメラ
	Actor* p_myCamera;

	// 自身のパーツ
	std::vector<Actor*> p_myParts;

	// 自身のHPゲージオブジェクト
	Actor* p_hpGauge;

	// HPゲージのデフォルトX座標
	unsigned short m_hpGaugeDefaultX;

	// HPゲージ画像の横幅
	int m_hpGaugeImgWidth;

	// 死亡処理
	void Die();

	// HPゲージの表示更新
	void UpdateHPGauge();
};

#endif