// ライブラリ・ヘッダ
#include <cmath>
#include "Math/VariableTransition.h"

#include "FighterMotor.h"
#include "Screen/Screen.h"
#include "World/WorldSettings.h"
#include "Actor/Actor.h"
#include "Input/ControllerInput.h"
#include "Component/Transform.h"
#include "Component/PhysicsCollider.h"

// コンストラクタ
FighterMotor::FighterMotor(Actor* owner, FighterMoveParameters move_params)
	: MonoBehavior(owner), m_moveParams(move_params)
{
	// 速度設定
	m_speed = move_params.defaultSpeed;
	m_targetSpeed = move_params.defaultSpeed;
}

// 更新
void FighterMotor::Update()
{
	// 速度更新
	UpdateSpeed();
}

// 初期化(復活時用)
void FighterMotor::InitMotor()
{
	// 速度設定
	m_speed = m_moveParams.defaultSpeed;
	m_targetSpeed = m_moveParams.defaultSpeed;

	// 制御用変数群の初期化
	m_yawSlopeAngle = 0.0f;
	m_currentTurnValue = 0.0f;
	m_pastTurnDot = 0.0f;
}

// パラメータの取得
FighterMoveParameters* FighterMotor::GetParameters()
{
	return &m_moveParams;
}

// マニュアル飛行
VECTOR FighterMotor::ManualFlight(float input_x, float input_y)
{
	// どのくらい動いているかを -1.0f ~ 1.0f で返す
	float result_x = 0.0f;
	float result_y = 0.0f;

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
	VECTOR linear_velocity = VScale(forward, m_speed);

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

	if (target_yawslopeangle > m_yawSlopeAngle)
	{
		float spd = VariableTransition_QuadraticFluctuation((target_yawslopeangle - m_yawSlopeAngle) / (m_moveParams.yawSlopeAngleMax * 2.0f),
			m_moveParams.yawSlopeAngleSpeedMin, m_moveParams.yawSlopeAngleSpeedMax);
		current_yawslopeangle = m_yawSlopeAngle + spd / Screen::FPS;
		if (current_yawslopeangle > target_yawslopeangle) { current_yawslopeangle = target_yawslopeangle; }
	}
	else if (target_yawslopeangle < m_yawSlopeAngle)
	{
		float spd = VariableTransition_QuadraticFluctuation((m_yawSlopeAngle - target_yawslopeangle) / (m_moveParams.yawSlopeAngleMax * 2.0f),
			m_moveParams.yawSlopeAngleSpeedMin, m_moveParams.yawSlopeAngleSpeedMax);
		current_yawslopeangle = m_yawSlopeAngle - spd / Screen::FPS;
		if (current_yawslopeangle < target_yawslopeangle) { current_yawslopeangle = target_yawslopeangle; }
	}
	else
	{
		current_yawslopeangle = target_yawslopeangle;
	}

	// 機体の軸方向設定
	VECTOR axis_z = VScale(forward, -1.0f);
	VECTOR direction = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	float rad = m_yawSlopeAngle * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);

	VECTOR axis_x = VAdd(VScale(direction, c), VScale(VCross(axis_z, direction), s));

	direction = pcs->GetDirection(VGet(0.0f, 1.0f, 0.0f));
	VECTOR axis_y = VGet(0.0f, 1.0f, 0.0f);

	// 角速度設定
	VECTOR control_angularvelocity = VGet(axis_x.x * pitch + axis_y.x * yaw,
		axis_x.y * pitch + axis_y.y * yaw,
		axis_x.z * pitch + axis_y.z * yaw);

	float yawslopeangle_changeamount = current_yawslopeangle - m_yawSlopeAngle;
	VECTOR yawslope_angularvelocity = VGet(axis_z.x * yawslopeangle_changeamount,
		axis_z.y * yawslopeangle_changeamount,
		axis_z.z * yawslopeangle_changeamount);
	m_yawSlopeAngle = current_yawslopeangle;

	VECTOR angular_velocity = VAdd(control_angularvelocity, yawslope_angularvelocity);

	// 速度設定
	pcs->SetLinerVelocity(linear_velocity);
	pcs->SetAngularVelocity(angular_velocity);

	// 返り値設定
	result_x = -m_yawSlopeAngle / m_moveParams.yawSlopeAngleMax;
	VECTOR result = VGet(result_x, -result_y, 0);
	if (VSize(result) > 1.0f)
	{
		result = VNorm(result);
	}
	
	return result;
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

	m_currentTurnValue = -VDot(VGet(0.0f, 1.0f, 0.0f), down);

	// 自機の向きの取得
	float pitch_dot = VDot(VGet(0.0f, 1.0f, 0.0f), forward);

	// 速度設定
	VECTOR linear_velocity = VScale(forward, m_speed);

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
	if (target_yawslopeangle > m_yawSlopeAngle)
	{
		float spd = VariableTransition_QuadraticFluctuation((target_yawslopeangle - m_yawSlopeAngle) / (m_moveParams.yawSlopeAngleMax * 2.0f),
			m_moveParams.yawSlopeAngleSpeedMin, m_moveParams.yawSlopeAngleSpeedMax);
		current_yawslopeangle = m_yawSlopeAngle + spd / Screen::FPS;
		if (current_yawslopeangle > target_yawslopeangle)
		{
			current_yawslopeangle = target_yawslopeangle;
		}
	}
	else if (target_yawslopeangle < m_yawSlopeAngle)
	{
		float spd = VariableTransition_QuadraticFluctuation((m_yawSlopeAngle - target_yawslopeangle) / (m_moveParams.yawSlopeAngleMax * 2.0f),
			m_moveParams.yawSlopeAngleSpeedMin, m_moveParams.yawSlopeAngleSpeedMax);
		current_yawslopeangle = m_yawSlopeAngle - spd / Screen::FPS;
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
	float yawslopeangle_changeamount = current_yawslopeangle - m_yawSlopeAngle;

	VECTOR axis_z = VScale(forward, -1.0f);
	VECTOR direction = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	float rad = m_yawSlopeAngle * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);

	VECTOR axis_x = VAdd(VScale(direction, c), VScale(VCross(axis_z, direction), s));

	// 角速度設定
	VECTOR angularvelocity = VGet(axis_x.x * pitch + axis_z.x * yawslopeangle_changeamount,
		axis_x.y * pitch + axis_z.y * yawslopeangle_changeamount,
		axis_x.z * pitch + axis_z.z * yawslopeangle_changeamount);
	m_yawSlopeAngle = current_yawslopeangle;

	// 速度設定
	pcs->SetLinerVelocity(linear_velocity);
	pcs->SetAngularVelocity(angularvelocity);

	// ピッチ・ヨー方向がニュートラルなら処理終了
	if (dot <= m_pastTurnDot)
	{
		pcs->SetAngularVelocity(VGet(0.0f, 0.0f, 0.0f));

		m_yawSlopeAngle = 0.0f;
		Transform* tr = m_owner->GetComponent<Transform>();
		VECTOR rote = tr->GetRotation();
		tr->SetRotation(CutPitchRoll(rote));

		return true;
	}
	m_pastTurnDot = dot;

	return false;
}

// ピッチ方向にターン
bool FighterMotor::PitchTurn(short turn_direction)
{
	// 入力・物理コライダーの取得
	PhysicsCollider* pcs = m_owner->GetComponent<PhysicsCollider>();

	// 自機の向きの取得
	VECTOR forward = pcs->GetDirection(VGet(0.0f, 0.0f, -1.0f));
	VECTOR up = pcs->GetDirection(VGet(0.0f, 1.0f, 0.0f));

	// 現在の姿勢取得
	float pitch_dot = VDot(VGet(0.0f, 1.0f, 0.0f), up);

	// 機体がひっくり返っていたなら処理終了
	if (pitch_dot >= m_pastTurnDot)
	{
		pcs->SetLinerVelocity(VGet(0.0f, 0.0f, 0.0f));
		pcs->SetAngularVelocity(VGet(0.0f, 0.0f, 0.0f));
		return false;
	}

	m_currentTurnValue = -pitch_dot;
	m_pastTurnDot = pitch_dot;

	// 速度設定
	VECTOR linear_velocity = VScale(forward, m_moveParams.minSpeed);

	float pitch = m_moveParams.pitchAngularVelocity * -turn_direction;

	// 機体の軸方向設定
	VECTOR axis_z = VScale(forward, -1.0f);
	VECTOR direction = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	float rad = m_yawSlopeAngle * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);

	VECTOR axis_x = VAdd(VScale(direction, c), VScale(VCross(axis_z, direction), s));

	// 角速度設定
	VECTOR angular_velocity = VGet(axis_x.x * pitch,
		axis_x.y * pitch,
		axis_x.z * pitch);

	// 速度設定
	pcs->SetLinerVelocity(linear_velocity);
	pcs->SetAngularVelocity(angular_velocity);

	return true;
}

// ロール方向にターン
bool FighterMotor::RollTurn()
{
	// 入力・物理コライダーの取得
	PhysicsCollider* pcs = m_owner->GetComponent<PhysicsCollider>();

	// 自機の向きの取得
	VECTOR forward = pcs->GetDirection(VGet(0.0f, 0.0f, -1.0f));
	VECTOR down = pcs->GetDirection(VGet(0.0f, -1.0f, 0.0f));

	// 現在の姿勢取得
	float dot = VDot(VGet(0.0f, 1.0f, 0.0f), down);

	// 機体がひっくり返っていたなら処理終了
	if (dot >= m_pastTurnDot)
	{
		m_speed = m_moveParams.defaultSpeed;
		pcs->SetLinerVelocity(VScale(forward, m_speed));
		pcs->SetAngularVelocity(VGet(0.0f, 0.0f, 0.0f));

		m_yawSlopeAngle = 0.0f;
		Transform* tr = m_owner->GetComponent<Transform>();
		VECTOR rote = tr->GetRotation();
		tr->SetRotation(CutPitchRoll(rote));

		return false;
	}

	m_currentTurnValue = -dot / 2.0f - 0.5f;
	m_pastTurnDot = dot;

	// 速度設定
	m_speed = m_moveParams.minSpeed + (m_moveParams.defaultSpeed - m_moveParams.minSpeed) * (1.0f + m_currentTurnValue);
	pcs->SetLinerVelocity(VScale(forward, m_speed));

	float roll = m_moveParams.rollAngularVelocityMax * (-m_currentTurnValue + m_moveParams.rollAngularVelocityMin);

	// 機体の軸方向設定
	VECTOR axis_z = VScale(forward, -1.0f);

	// 角速度設定
	VECTOR angular_velocity = VGet(axis_z.x * roll,
		axis_z.y * roll,
		axis_z.z * roll);

	// 速度設定
	pcs->SetAngularVelocity(angular_velocity);

	return true;
}

// きりもみ回転の角度まで傾く
bool FighterMotor::SpinningDiveToLean(short spin_direction)
{
	// 物理コライダーの取得
	PhysicsCollider* pcs = m_owner->GetComponent<PhysicsCollider>();

	// 自機の向きの取得
	VECTOR right = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	float roll_dot = VDot(VGet(0.0f, 1.0f, 0.0f), right);
	float target_dot = std::cos(m_moveParams.spinningDiveRollAngle * DX_PI / 180.0f);

	// 指定された角度まで傾いていたら処理終了
	if (((target_dot - std::abs(roll_dot)) / target_dot) <= 0.0f)
	{
		//pcs->SetLinerVelocity(VGet(0.0f, 0.0f, 0.0f));
		//pcs->SetAngularVelocity(VGet(0.0f, 0.0f, 0.0f));
		return false;
	}

	VECTOR forward = pcs->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	// 機体の軸方向設定
	VECTOR axis_z = VScale(forward, -1.0f);
	
	//float roll = (m_moveParams.spinningDiveRollVelocity / Screen::FPS) * ((target_dot - std::abs(roll_dot)) / target_dot);
	float roll = m_moveParams.spinningDiveRollVelocity / Screen::FPS;

	VECTOR angular_velocity = VGet(axis_z.x * roll, axis_z.y * roll, axis_z.z * roll);

	// 速度設定
	pcs->SetLinerVelocity(VScale(forward, m_speed));
	pcs->SetAngularVelocity(angular_velocity);

	return true;
}

// ピッチ方向にスピン
void FighterMotor::PitchDownSpin()
{
	// 物理コライダーの取得
	Transform* tr = m_owner->GetComponent<Transform>();
	PhysicsCollider* pcs = m_owner->GetComponent<PhysicsCollider>();

	// 自機の向きの取得
	VECTOR forward = pcs->GetDirection(VGet(0.0f, 0.0f, -1.0f));
	VECTOR right = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	// 速度設定
	float pitch = -m_moveParams.spinningDivePitchVelocity / Screen::FPS;

	VECTOR liner_velocity = VAdd(VScale(forward, m_speed), VGet(0.0f, -m_moveParams.spinningDiveDescentSpeed, 0.0f));
	VECTOR angular_velocity = VGet(right.x * pitch, right.y * pitch, right.z * pitch);

	pcs->SetLinerVelocity(liner_velocity);
	pcs->SetAngularVelocity(angular_velocity);
}

// きりもみ終了後の姿勢を整える
bool FighterMotor::SpinningDiveAdjust(short spin_direction)
{
	// 物理コライダーの取得
	PhysicsCollider* pcs = m_owner->GetComponent<PhysicsCollider>();

	// 自機の向きの取得
	VECTOR forward = pcs->GetDirection(VGet(0.0f, 0.0f, -1.0f));
	VECTOR right = pcs->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	//VECTOR reference_right = VNorm(VCross(forward, VGet(0.0f, 1.0f, 0.0f)));
	//float dot = VDot(right, reference_right);

	float roll_dot = VDot(VGet(0.0f, 1.0f, 0.0f), right);
	float target_dot = 1.0f;
	//printfDx("%f\n", roll_dot);

	// 指定された角度まで傾いていたら処理終了
	if (roll_dot >= 0.0f)
	{
		pcs->SetLinerVelocity(VGet(0.0f, 0.0f, 0.0f));
		pcs->SetAngularVelocity(VGet(0.0f, 0.0f, 0.0f));
	
		m_yawSlopeAngle = 0.0f;
		Transform* tr = m_owner->GetComponent<Transform>();
		VECTOR rote = tr->GetRotation();
		tr->SetRotation(CutPitchRoll(rote));
	
		return false;
	}

	// 機体の軸方向設定
	VECTOR axis_z = VScale(forward, -1.0f);

	//float roll = (m_moveParams.spinningDiveRollVelocity / Screen::FPS) * ((target_dot - std::abs(roll_dot)) / target_dot);
	float roll = -m_moveParams.spinningDiveRollVelocity / Screen::FPS;

	VECTOR angular_velocity = VGet(axis_z.x * roll, axis_z.y * roll, axis_z.z * roll);

	// 速度設定
	pcs->SetLinerVelocity(VScale(forward, m_speed));
	pcs->SetAngularVelocity(angular_velocity);

	// ピッチ・ヨー方向がニュートラルなら処理終了
	//if (dot <= m_pastTurnDot)
	//{
	//	pcs->SetAngularVelocity(VGet(0.0f, 0.0f, 0.0f));
	//
	//	m_yawSlopeAngle = 0.0f;
	//	Transform* tr = m_owner->GetComponent<Transform>();
	//	VECTOR rote = tr->GetRotation();
	//	tr->SetRotation(CutPitchRoll(rote));
	//
	//	return false;
	//}
	//m_pastTurnDot = dot;

	return true;
}

// 目標速度設定
void FighterMotor::SetTargetSpeed(float target)
{
	m_targetSpeed = target;
}

// 目標速度をデフォルトに設定
void FighterMotor::SetTargetSpeedDefault()
{
	m_targetSpeed = m_moveParams.defaultSpeed;
}

// 目標速度を最高速度に設定
void FighterMotor::SetTargetSpeedMax()
{
	m_targetSpeed = m_moveParams.maxSpeed;
}

// 目標速度を最低速度に設定
void FighterMotor::SetTargetSpeedMin()
{
	m_targetSpeed = m_moveParams.minSpeed;
}

// 速度の取得
float FighterMotor::GetSpeed() const
{
	return m_speed;
}

// 姿勢判定用の内積値を設定
// 初期設定用
void FighterMotor::SetPastTurnDot(float value)
{
	m_pastTurnDot = value;
}

// ターンの進行値を取得
float FighterMotor::GetCurrentTurnValue() const
{
	return m_currentTurnValue;
}

// 飛行速度の更新
void FighterMotor::UpdateSpeed()
{
	if (m_speed < m_targetSpeed)
	{
		m_speed += (m_moveParams.acceleration / Screen::FPS);

		if (m_speed > m_targetSpeed)
		{
			m_speed = m_targetSpeed;
		}
	}
	else if (m_speed > m_targetSpeed)
	{
		m_speed -= (m_moveParams.deceleration / Screen::FPS);

		if (m_speed < m_targetSpeed)
		{
			m_speed = m_targetSpeed;
		}
	}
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
