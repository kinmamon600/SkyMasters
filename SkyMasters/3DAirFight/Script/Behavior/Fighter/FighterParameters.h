#ifndef _FIGHTERPARAMETERS_H
#define _FIGHTERPARAMETERS_H

// ライブラリ・ヘッダ
#include "DxLib.h"

/// <summary>
/// 自機の移動パラメータ群
/// </summary>
struct FighterMoveParameters
{
	float pitchAngularVelocity = 1.2f;			// ピッチ角速度
	float pitchAngleMax = 25.0f;				// 最大ピッチ角

	float yawAngularVelocity = 0.7f;			// ヨー角速度
	float yawSlopeAngleMax = 60.0f;				// ヨーの時どのくらい傾くか

	float rollAngularVelocityMax = 8.0f;		// 最大ロール角速度(ターン用)
	float rollAngularVelocityMin = 0.25f;		// 最小ロール角速度(ターン用)

	float yawSlopeAngleSpeedMax = 100.0f;		// 傾く角速度の最大値
	float yawSlopeAngleSpeedMin = 50.0f;		// 傾く角速度の最小値

	float spinningDiveRollAngle = 30.0f;		// きりもみ時のロール角
	float spinningDiveRollVelocity = 300.0f;	// きりもみ時のロール速度
	float spinningDivePitchVelocity = 400.0f;	// きりもみ時のピッチ速度
	float spinningDiveDescentSpeed = 90.0f;		// きりもみ時の降下速度

	float maxSpeed = 500.0f;					// 最高速度
	float defaultSpeed = 300.0f;				// 通常速度
	float minSpeed = 130.0f;					// 最低速度

	float acceleration = 500.0f;				// 加速度
	float deceleration = 500.0f;				// 減速度
};

/// <summary>
/// 自機のカメラ制御用パラメータ群
/// </summary>
struct FighterCameraParameters
{
	const float cameraFixationOffset = 37.0f;		// 注視点のオフセット
	const float cameraDefaultPitchAngle = 3.0f;		// ニュートラル時のカメラ傾き
	const float cameraDistance = 85.0f;				// 注視点とカメラの間隔

	const float cameraCenterAreaX = -50.0f;			// 画面上のカメラ移動範囲X
	const float cameraCenterAreaUp = -43.0f;		// 画面上のカメラ上方向移動範囲
	const float cameraCenterAreaDown = -110.0f;		// 画面上のカメラ下方向移動範囲

	const float cameraYawAngle = 10.0f;				// カメラのヨー方向最大角度
	const float cameraPitchAngleUp = 6.0f;			// カメラのピッチ上方向最大角度
	const float cameraPitchAngleDown = 2.0f;		// カメラのピッチ下方向最大角度

	const float cameraTurnDistanceX = 5.8f;			// X方向の間隔補正値
	const float cameraTurnDistanceY = 3.15f;		// Y方向の間隔補正値

	const float cameraAutomaticSpeed = 300.0f;		// オートマチック制御時のカメラ移動速度
	const float cameraFixationSpeed = 1.0f;			// オートマチック制御時の注視点移動速度

	const float correctionValueY_Max = 10.0f;		// カメラの最大座標補正値Y
	const float correctionValueY_Min = -2.0f;		// カメラの最小座標補正値Y

	const float maxFov = 90.0f;						// 最大視野角
	const float defaultFov = 70.0f;					// 通常視野角
	const float minFov = 50.0f;						// 最小視野角

	const float fovSpeed = 100.0f;					// 視野角の変化速度

	const float m_reticleDistance = 100.0f;			// レティクルの距離

	VECTOR dispAreaMin = VGet(0.0f, 0.0f, 0.0f);	// 画面専有範囲
	VECTOR dispAreaMax = VGet(0.0f, 0.0f, 0.0f);

	VECTOR dispCenter = VGet(0.0f, 0.0f, 0.0f);		// 画面中心
};

#endif