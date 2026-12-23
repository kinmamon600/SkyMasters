#ifndef _FIGHTERCAMERA_H
#define _FIGHTERCAMERA_H

// ライブラリ・ヘッダ
#include "Behavior/MonoBehavior.h"
#include "FighterParameters.h"

// 前方宣言
class Actor;

/// <summary>
/// 自機のカメラを実際に制御するクラス
/// </summary>
class FighterCamera : public MonoBehavior
{
public:
	// コンストラクタ
	FighterCamera(Actor* owner, Actor* fighter, FighterCameraParameters camera_params);

	// デストラクタ
	~FighterCamera() {}

	// 更新
	void Update() override;

	// マニュアル操作時のカメラ
	void Manual(float x_value, float y_value);

	// ターン(セットアップ時)のカメラ
	float TurnSetUp();

	// ターン(ピッチ方向ターン時)のカメラ
	void TurnPitch(float correction_value);

	// ターン(ロール方向ターン時)のカメラ
	void TurnRoll();

	// ターン時の注視点制御
	void TurnFixation();

	// きりもみ時のカメラ
	void SpinningDive(float correction_value);

	// 指定位置まで移動するカメラ
	bool ChaseCamera();

	// カメラを揺らす
	void ToShake(unsigned short power = 60, unsigned short step = 2);

	// 目標視野角設定
	void SetTargetFov(float target);

	// 目標視野角をデフォルトに設定
	void SetTargetFovDefault();

	// 目標視野角を最大に設定
	void SetTargetFovMax();

	// 目標視野角を最小に設定
	void SetTargetFovMin();

private:
	// 自機のカメラパラメータ群
	FighterCameraParameters m_cameraParams = {};

	// 自機のアクター
	Actor* p_myFighter;

	// 現在の視野角
	float m_fov;

	// ターゲット視野角
	float m_targetFov;

	// カメラの揺れのステップ
	unsigned short m_shakingStep = 0;

	// 揺れ(カメラの中心座標のずれ)の値
	short m_shakingX = 0;
	short m_shakingY = 0;

	// カメラの揺れの更新
	void UpdateShaking();

	// 視野角の更新
	void UpdateFov();

	// 画面中心の設定
	void SetMyDispCenter(int x, int y);
};

#endif