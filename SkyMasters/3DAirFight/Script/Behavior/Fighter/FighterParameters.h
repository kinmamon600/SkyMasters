#ifndef _FIGHTERPARAMETERS_H
#define _FIGHTERPARAMETERS_H

// ライブラリ・ヘッダ
#include "DxLib.h";

/// <summary>
/// 自機の移動パラメータ群
/// </summary>
struct FighterMoveParameters
{
	const float pitchAngularVelocity = 1.2f;	// ピッチ角速度
	const float pitchAngleMax = 25.0f;			// 最大ピッチ角

	const float yawAngularVelocity = 0.7f;		// ヨー角速度
	const float yawSlopeAngleMax = 60.0f;		// ヨーの時どのくらい傾くか

	const float rollAngularVelocityMax = 8.0f;	// 最大ロール角速度(ターン用)
	const float rollAngularVelocityMin = 0.25f;	// 最小ロール角速度(ターン用)

	const float yawSlopeAngleSpeedMax = 100.0f;	// 傾く角速度の最大値
	const float yawSlopeAngleSpeedMin = 50.0f;	// 傾く角速度の最小値

	float maxSpeed = 500.0f;					// 最高速度
	float defaultSpeed = 300.0f;				// 通常速度
	float minSpeed = 130.0f;					// 最低速度

	float acceleration = 500.0f;				// 加速度
	float deceleration = 500.0f;				// 減速度

	float currentSpeed = defaultSpeed;			// 前に進む速度 ブーストとかエアブレーキのときはコレを変更
	float yawSlopeAngle = 0.0f;					// 現状どのくらい傾いているか

	short m_automaticDirection = 0;				// オートマチック動作の向き
};

/// <summary>
/// 自機のカメラ制御用パラメータ群
/// </summary>
struct FighterCameraParameters
{
	const float cameraFixationOffset = 80.0f;		// 注視点のオフセット
	const float cameraDefaultPitchAngle = 3.0f;		// ニュートラル時のカメラ傾き
	const float cameraDistance = 140.0f;			// 注視点とカメラの間隔

	const float cameraCenterAreaX = 40.0f;			// 画面上のカメラ移動範囲X
	const float cameraCenterAreaY = 30.0f;			// 画面上のカメラ移動範囲Y

	const float cameraYawAngle = 8.75f;				// カメラのヨー方向最大角度
	const float cameraPitchAngle = 4.5f;			// カメラのピッチ方向最大角度

	const float cameraTurnDistanceX = 9.4f;			// X方向の間隔補正値
	const float cameraTurnDistanceY = 7.5f;			// Y方向の間隔補正値

	const float cameraAutomaticSpeed = 300.0f;		// オートマチック制御時のカメラ移動速度
	const float cameraFixationSpeed = 1.0f;			// オートマチック制御時の注視点移動速度

	const float maxFov = 75.0f;						// 最大視野角
	const float defaultFov = 60.0f;					// 通常視野角
	const float minFov = 50.0f;						// 最小視野角

	const float m_reticleDistance = 100.0f;			// レティクルの距離

	VECTOR dispAreaMin = VGet(0.0f, 0.0f, 0.0f);	// 画面専有範囲
	VECTOR dispAreaMax = VGet(0.0f, 0.0f, 0.0f);

	VECTOR dispCenter = VGet(0.0f, 0.0f, 0.0f);		// 画面中心

};

#endif