// ライブラリ・ヘッダ
#include <cmath>
#include "Math/VariableTransition.h"

#include "FighterMotor.h"
#include "Screen/Screen.h"
#include "World/WorldSettings.h"
#include "Actor/Actor.h"
#include "Component/Input.h"
#include "Input/ControllerInput.h"
#include "Component/Transform.h"
#include "Component/PhysicsCollider.h"

// マニュアル飛行
void FighterMotor::ManualFlight()
{
	// どのくらい動いているかを -1.0f ~ 1.0f で返す
	float result_x = 0.0f;
	float result_y = 0.0f;

	// 入力の取得
	Input* input = m_owner->GetComponent<Input>();
	float input_x = (float)(input->GetAnalog(Input::LX));
	float input_y = (float)(input->GetAnalog(Input::LY));

	Transform* tr = m_owner->GetComponent<Transform>();
	VECTOR pos = tr->GetPosition();

	// エリア判定
	float area_height05 = WorldSettings::WorldLength * 0.1f;
	float area_height10 = WorldSettings::WorldLength * 0.2f;

	// 天井付近
	if (pos.y >= WorldSettings::WorldLength)
	{
		if (input_y > 0.0f)
		{
			input_y = 0.0f;
		}
	}
	else if (pos.y > WorldSettings::WorldLength - area_height05)
	{
		if (input_y > 0.0f)
		{
			input_y *= (WorldSettings::WorldLength - pos.y) / area_height05;
		}
	}

	// 地面付近
	if (pos.y <= WorldSettings::FloorHeight + area_height10)
	{
		if (input_y < 0.0f)
		{
			input_y = 0.0f;
		}
	}
	else if (pos.y < WorldSettings::FloorHeight + area_height10)
	{
		if (input_y < 0.0f)
		{
			input_y *= -(WorldSettings::FloorHeight + area_height10 - pos.y) / area_height05;
		}
	}

	// 物理コライダーの取得
	PhysicsCollider* pcs = m_owner->GetComponent<PhysicsCollider>();

	// 自機の向きの取得
	VECTOR forward = pcs->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	// 速度設定
	VECTOR linear_velocity = VScale(forward, m_moveParams.currentSpeed);

	// 角速度設定 & ヨー時の傾き設定
	// プレイヤー操作時で無ければ0
	float pitch = 0.0f;
	float yaw = 0.0f;

	float current_yawslopeangle = 0.0f;
	float target_yawslopeangle = 0.0f;

	// ピッチの角速度設定
	float pitch_dot = VDot(VGet(0.0f, 1.0f, 0.0f), forward);
	float pitch_target = (1.0f - std::abs(pitch_dot)) * (m_moveParams.pitchAngleMax / 180.0f * DX_PI) * input_y / ANALOG_INPUT_MAX;
	pitch = (pitch_dot - pitch_target) * (90.0f / m_moveParams.pitchAngleMax) * m_moveParams.pitchAngularVelocity;
	result_y = pitch_dot * (90.0f / m_moveParams.pitchAngleMax);

	// ヨーの角速度設定
	yaw = -input_x / ANALOG_INPUT_MAX * m_moveParams.yawAngularVelocity;

	// ヨーの傾き設定
	target_yawslopeangle = -input_x / ANALOG_INPUT_MAX * m_moveParams.yawSlopeAngleMax;

	if (target_yawslopeangle > m_moveParams.yawSlopeAngle)
	{
		float spd = VariableTransition_QuadraticFluctuation((target_yawslopeangle - m_moveParams.yawSlopeAngle) / (m_moveParams.yawSlopeAngleMax * 2.0f),
			m_moveParams.yawSlopeAngleSpeedMin, m_moveParams.yawSlopeAngleSpeedMax);
		current_yawslopeangle = m_moveParams.yawSlopeAngle + spd / Screen::FPS;
		if (current_yawslopeangle > target_yawslopeangle) { current_yawslopeangle = target_yawslopeangle; }
	}
	else if (target_yawslopeangle < m_moveParams.yawSlopeAngle)
	{
		float spd = VariableTransition_QuadraticFluctuation((m_moveParams.yawSlopeAngle - target_yawslopeangle) / (m_moveParams.yawSlopeAngleMax * 2.0f),
			m_moveParams.yawSlopeAngleSpeedMin, m_moveParams.yawSlopeAngleSpeedMax);
		current_yawslopeangle = m_moveParams.yawSlopeAngle - spd / Screen::FPS;
		if (current_yawslopeangle < target_yawslopeangle) { current_yawslopeangle = target_yawslopeangle; }
	}
	else
	{
		current_yawslopeangle = target_yawslopeangle;
	}

	// 機体の軸方向設定
	VECTOR axis_z = VScale(forward, -1.0f);
	VECTOR direction = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	float rad = m_moveParams.yawSlopeAngle * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);

	VECTOR axis_x = VAdd(VScale(direction, c), VScale(VCross(axis_z, direction), s));

	direction = pcs->GetDirection(VGet(0.0f, 1.0f, 0.0f));
	VECTOR axis_y = VGet(0.0f, 1.0f, 0.0f);

	// 角速度設定
	VECTOR control_angularvelocity = VGet(axis_x.x * pitch + axis_y.x * yaw,
		axis_x.y * pitch + axis_y.y * yaw,
		axis_x.z * pitch + axis_y.z * yaw);

	float yawslopeangle_changeamount = current_yawslopeangle - m_moveParams.yawSlopeAngle;
	VECTOR yawslope_angularvelocity = VGet(axis_z.x * yawslopeangle_changeamount,
		axis_z.y * yawslopeangle_changeamount,
		axis_z.z * yawslopeangle_changeamount);
	m_moveParams.yawSlopeAngle = current_yawslopeangle;

	VECTOR angular_velocity = VAdd(control_angularvelocity, yawslope_angularvelocity);

	// 速度設定
	pcs->SetLinerVelocity(linear_velocity);
	pcs->SetAngularVelocity(angular_velocity);

	// 返り値設定
	//result_x = -fighter->m_yawSlopeAngle / fighter->m_yawSlopeAngleMax;
	//VECTOR result = VGet(result_x, -result_y, 0);
	//if (VSize(result) > 1.0f)
	//{
	//	result = VNorm(result);
	//}
	//
	//return result;
}

// 機体姿勢をニュートラルに戻す
bool FighterMotor::ReturnNeutral()
{
	// 入力・物理コライダーの取得
	PhysicsCollider* pcs = m_owner->GetComponent<PhysicsCollider>();

	// 現在の姿勢取得
	VECTOR forward = pcs->GetDirection(VGet(0.0f, 0.0f, -1.0f));
	VECTOR down = pcs->GetDirection(VGet(0.0f, -1.0f, 0.0f));
	VECTOR right = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	VECTOR reference_right = VNorm(VCross(forward, VGet(0.0f, 1.0f, 0.0f)));
	float dot = VDot(right, reference_right);

	m_moveParams.currentSpeed -= (m_moveParams.deceleration / Screen::FPS);

	if (m_moveParams.currentSpeed < m_moveParams.minSpeed)
	{
		m_moveParams.currentSpeed = m_moveParams.minSpeed;
	}

	// ピッチ・ヨー方向がニュートラルなら処理終了
	if (dot <= m_pastTurnDot && (m_moveParams.currentSpeed == m_moveParams.minSpeed))
	{
		pcs->SetLinerVelocity(VGet(0.0f, 0.0f, 0.0f));
		pcs->SetAngularVelocity(VGet(0.0f, 0.0f, 0.0f));

		m_moveParams.yawSlopeAngle = 0.0f;
		Transform* tr = m_owner->GetComponent<Transform>();
		VECTOR rote = tr->GetRotation();
		tr->SetRotation(CutPitchRoll(rote));

		return true;
	}

	m_currentTurnValue = -VDot(VGet(0.0f, 1.0f, 0.0f), down);
	m_pastTurnDot = dot;

	// 自機の向きの取得
	float pitch_dot = VDot(VGet(0.0f, 1.0f, 0.0f), forward);

	// 速度設定
	VECTOR linear_velocity = VScale(forward, m_moveParams.currentSpeed);

	// 角速度設定 & ヨー時の傾き設定
	float pitch = 0.0f;

	float current_yawslopeangle = 0.0f;
	float target_yawslopeangle = 0.0f;

	// ピッチの角速度設定
	pitch = pitch_dot * (90.0f / m_moveParams.pitchAngleMax) * m_moveParams.pitchAngularVelocity;

	if (std::abs(pitch) < (m_moveParams.pitchAngularVelocity) / 10.0f)
	{
		if (pitch_dot > 0.0f)
		{
			pitch = (m_moveParams.pitchAngularVelocity) / 10.0f;
		}
		else if (pitch_dot < 0.0f)
		{
			pitch = -(m_moveParams.pitchAngularVelocity) / 10.0f;
		}
		else
		{
			pitch = 0.0f;
		}
	}

	// ヨーの傾き設定
	if (target_yawslopeangle > m_moveParams.yawSlopeAngle)
	{
		float spd = VariableTransition_QuadraticFluctuation((target_yawslopeangle - m_moveParams.yawSlopeAngle) / (m_moveParams.yawSlopeAngleMax * 2.0f),
			m_moveParams.yawSlopeAngleSpeedMin, m_moveParams.yawSlopeAngleSpeedMax);
		current_yawslopeangle = m_moveParams.yawSlopeAngle + spd / Screen::FPS;
		if (current_yawslopeangle > target_yawslopeangle)
		{
			current_yawslopeangle = target_yawslopeangle;
		}
	}
	else if (target_yawslopeangle < m_moveParams.yawSlopeAngle)
	{
		float spd = VariableTransition_QuadraticFluctuation((m_moveParams.yawSlopeAngle - target_yawslopeangle) / (m_moveParams.yawSlopeAngleMax * 2.0f),
			m_moveParams.yawSlopeAngleSpeedMin, m_moveParams.yawSlopeAngleSpeedMax);
		current_yawslopeangle = m_moveParams.yawSlopeAngle - spd / Screen::FPS;
		if (current_yawslopeangle < target_yawslopeangle)
		{
			current_yawslopeangle = target_yawslopeangle;
		}
	}
	else
	{
		current_yawslopeangle = target_yawslopeangle;
	}

	// 機体の軸方向設定
	float yawslopeangle_changeamount = current_yawslopeangle - m_moveParams.yawSlopeAngle;

	VECTOR axis_z = VScale(forward, -1.0f);
	VECTOR direction = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	float rad = m_moveParams.yawSlopeAngle * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);

	VECTOR axis_x = VAdd(VScale(direction, c), VScale(VCross(axis_z, direction), s));

	// 角速度設定
	VECTOR angularvelocity = VGet(axis_x.x * pitch + axis_z.x * yawslopeangle_changeamount,
		axis_x.y * pitch + axis_z.y * yawslopeangle_changeamount,
		axis_x.z * pitch + axis_z.z * yawslopeangle_changeamount);
	m_moveParams.yawSlopeAngle = current_yawslopeangle;

	// 速度設定
	pcs->SetLinerVelocity(linear_velocity);
	pcs->SetAngularVelocity(angularvelocity);

	return false;
}

// 回転のピッチ・ロールをカットする(ヨーのみにして地面と水平にする)
VECTOR FighterMotor::CutPitchRoll(VECTOR rote)
{
	if (fabsf(rote.x) < 90.0f)
	{
		rote.x = 0.0f;
	}
	else if (fabsf(rote.x - 180.0f) < 90.0f)
	{
		rote.x = 180.0f;
	}
	else if (fabsf(rote.x + 180.0f) < 90.0f)
	{
		rote.x = -180.0f;
	}

	if (fabsf(rote.z) < 90.0f)
	{
		rote.z = 0.0f;
	}
	else if (fabsf(rote.z - 180.0f) < 90.0f)
	{
		rote.z = 180.0f;
	}
	else if (fabsf(rote.z + 180.0f) < 90.0f)
	{
		rote.z = -180.0f;
	}

	return rote;
}
