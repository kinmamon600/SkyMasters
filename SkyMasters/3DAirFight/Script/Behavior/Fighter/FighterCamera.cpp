// ライブラリ・ヘッダ
#include <cmath>

#include "FighterCamera.h"
#include "FighterMotor.h"
#include "Actor/Actor.h"
#include "Component/Camera.h"
#include "Component/Transform.h"
#include "Component/PhysicsCollider.h"

FighterCamera::FighterCamera(Actor* owner, Actor* fighter, FighterCameraParameters camera_params)
	: MonoBehavior(owner), p_myFighter(fighter), m_cameraParams(camera_params)
{
	m_fov = camera_params.defaultFov;
	m_targetFov = camera_params.defaultFov;
}

// 更新
void FighterCamera::Update()
{
	// 揺れの更新
	UpdateShaking();

	// 視野角の更新
	UpdateFov();
}

// マニュアル操作時のカメラ
void FighterCamera::Manual(float x_value, float y_value)
{
	// コンポーネントの取得
	Camera* my_camera = m_owner->GetComponent<Camera>();

	Transform* fighter_tr = p_myFighter->GetComponent<Transform>();
	PhysicsCollider* fighter_pc = p_myFighter->GetComponent<PhysicsCollider>();

	// 自機の座標と向きの取得
	VECTOR fighter_pos = fighter_tr->GetPosition();
	VECTOR fighter_forward = fighter_pc->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	// 注視点の設定
	VECTOR fixation_pos = VNorm(VGet(fighter_forward.x, 0, fighter_forward.z));
	fixation_pos = VAdd(VScale(fixation_pos, m_cameraParams.cameraFixationOffset), fighter_pos);
	my_camera->SetTarget(fixation_pos);

	// カメラ座標の設定
	VECTOR camera_pos = VNorm(VGet(-fighter_forward.x, 0, -fighter_forward.z));

	// カメラをロドリゲスの回転公式で自機正面が見えるよう位置調整
	VECTOR axis = fighter_pc->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	float pitch_angle = 0.0f;
	float center_y = 0.0f;

	if (y_value < 0)
	{
		pitch_angle = m_cameraParams.cameraPitchAngleUp;
		center_y = m_cameraParams.cameraCenterAreaUp;
	}
	else
	{
		pitch_angle = m_cameraParams.cameraPitchAngleDown;
		center_y = m_cameraParams.cameraCenterAreaDown;
	}

	float rad = ((-m_cameraParams.cameraDefaultPitchAngle * (1.0f - abs(y_value))) + pitch_angle * y_value) * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);
	camera_pos = VAdd(VScale(camera_pos, c), VScale(VCross(axis, camera_pos), s));

	axis = VGet(0.0f, 1.0f, 0.0f);
	rad = (m_cameraParams.cameraYawAngle * -x_value) * DX_PI_F / 180.0f;
	c = std::cos(rad);
	s = std::sin(rad);
	camera_pos = VAdd(VScale(camera_pos, c), VScale(VCross(axis, camera_pos), s));

	camera_pos = VAdd(VScale(camera_pos, m_cameraParams.cameraDistance - (abs(x_value) * m_cameraParams.cameraTurnDistanceX + abs(y_value) * m_cameraParams.cameraTurnDistanceY)), fixation_pos);

	my_camera->SetPosition(camera_pos);

	SetMyDispCenter((int)(x_value * m_cameraParams.cameraCenterAreaX), (int)(y_value * center_y));
}

// ターン(セットアップ時)のカメラ
float FighterCamera::TurnSetUp()
{
	// カメラコンポーネントと座標の取得
	Camera* camera = m_owner->GetComponent<Camera>();
	VECTOR camera_pos = camera->GetPosition();

	// 自機のコンポーネント取得
	Transform* fighter_tr = p_myFighter->GetComponent<Transform>();
	PhysicsCollider* fighter_pc = p_myFighter->GetComponent<PhysicsCollider>();

	// ターゲット座標の設定
	// 自機の座標と向きの取得
	VECTOR fighter_pos = fighter_tr->GetPosition();
	VECTOR fighter_forward = fighter_pc->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	// 注視点の設定
	VECTOR fixation_pos = VNorm(VGet(fighter_forward.x, 0, fighter_forward.z));
	fixation_pos = VAdd(VScale(fixation_pos, m_cameraParams.cameraFixationOffset), fighter_pos);

	VECTOR target_pos = VNorm(VGet(-fighter_forward.x, 0, -fighter_forward.z));

	// カメラをロドリゲスの回転公式で自機正面が見えるよう位置調整
	VECTOR axis = fighter_pc->GetDirection(VGet(1.0f, 0.0f, 0.0f));
	float rad = -m_cameraParams.cameraDefaultPitchAngle * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);
	target_pos = VAdd(VScale(target_pos, c), VScale(VCross(axis, target_pos), s));

	axis = VGet(0.0f, 1.0f, 0.0f);
	rad = 0.0f;
	c = std::cos(rad);
	s = std::sin(rad);
	target_pos = VAdd(VScale(target_pos, c), VScale(VCross(axis, target_pos), s));

	target_pos = VAdd(VScale(target_pos, m_cameraParams.cameraDistance), fixation_pos);

	// カメラ座標の設定
	float move_value = m_cameraParams.cameraAutomaticSpeed / Screen::FPS;
	VECTOR vec = VAdd(target_pos, VScale(camera_pos, -1.0f));

	if (std::abs(VSize(vec)) > move_value)
	{
		vec = VScale(VNorm(vec), move_value);
	}

	camera_pos = VAdd(camera_pos, vec);

	camera->SetPosition(camera_pos);
	camera->SetTarget(fixation_pos);

	return camera_pos.y - fighter_pos.y;
}

// ターン(ピッチ方向ターン時)のカメラ
void FighterCamera::TurnPitch(float correction_value)
{
	// カメラコンポーネントと座標の取得
	Camera* camera = m_owner->GetComponent<Camera>();
	VECTOR camera_pos = camera->GetPosition();

	// 自機のコンポーネントの取得
	Transform* fighter_tr = p_myFighter->GetComponent<Transform>();
	PhysicsCollider* fighter_pc = p_myFighter->GetComponent<PhysicsCollider>();
	FighterMotor* fighter_motor = p_myFighter->GetComponent<FighterMotor>();

	// 自機の座標の取得
	VECTOR fighter_pos = fighter_tr->GetPosition();
	VECTOR fighter_forward = fighter_pc->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	// 注視点の設定
	VECTOR fixation_pos = VNorm(VGet(fighter_forward.x, 0, fighter_forward.z));
	fixation_pos = VAdd(VScale(fixation_pos, m_cameraParams.cameraFixationOffset), fighter_pos);

	// カメラ設定
	float correction_y = 0.0f;

	if (fighter_motor->GetCurrentTurnValue() < 0.0f)
	{
		correction_y = fighter_motor->GetCurrentTurnValue() * fighter_motor->GetCurrentTurnValue() * (std::abs(m_cameraParams.correctionValueY_Min) + 1.0f) + m_cameraParams.correctionValueY_Min;
		fixation_pos = VAdd(fixation_pos, VScale(VAdd(fighter_pos, VScale(fixation_pos, -1.0f)), 1.0f - std::abs(fighter_motor->GetCurrentTurnValue())));
		camera->SetTarget(fixation_pos);
	}
	else
	{
		correction_y = fighter_motor->GetCurrentTurnValue() * fighter_motor->GetCurrentTurnValue() * (m_cameraParams.correctionValueY_Max - m_cameraParams.correctionValueY_Min) + m_cameraParams.correctionValueY_Min;
		camera->SetTarget(fighter_pos);
	}

	camera_pos = VGet(camera_pos.x, fighter_pos.y + (correction_y * correction_value), camera_pos.z);
	camera->SetPosition(camera_pos);
}

// ターン(ロール方向ターン時)のカメラ
void FighterCamera::TurnRoll()
{
	// カメラコンポーネントと座標の取得
	Camera* camera = m_owner->GetComponent<Camera>();
	VECTOR camera_pos = camera->GetPosition();

	// 自機のコンポーネントの取得
	Transform* fighter_tr = p_myFighter->GetComponent<Transform>();
	PhysicsCollider* fighter_pc = p_myFighter->GetComponent<PhysicsCollider>();
	FighterMotor* fighter_motor = p_myFighter->GetComponent<FighterMotor>();

	// ターゲット座標の設定
	// 自機の座標と向きの取得
	VECTOR fighter_pos = fighter_tr->GetPosition();
	VECTOR fighter_forward = fighter_pc->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	// 注視点の設定
	VECTOR fixation_pos = VNorm(VGet(fighter_forward.x, 0, fighter_forward.z));
	fixation_pos = VAdd(VScale(fixation_pos, m_cameraParams.cameraFixationOffset), fighter_pos);

	VECTOR target_pos = VNorm(VGet(-fighter_forward.x, 0, -fighter_forward.z));

	// カメラをロドリゲスの回転公式で自機正面が見えるよう位置調整
	VECTOR axis = fighter_pc->GetDirection(VGet(1.0f, 0.0f, 0.0f));
	float rad = -m_cameraParams.cameraDefaultPitchAngle * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);
	target_pos = VAdd(VScale(target_pos, c), VScale(VCross(axis, target_pos), s));

	axis = VGet(0.0f, 1.0f, 0.0f);
	rad = 0.0f;
	c = std::cos(rad);
	s = std::sin(rad);
	target_pos = VAdd(VScale(target_pos, c), VScale(VCross(axis, target_pos), s));

	target_pos = VAdd(VScale(target_pos, m_cameraParams.cameraDistance), fixation_pos);

	// カメラ座標の設定
	float move_value = m_cameraParams.cameraAutomaticSpeed / Screen::FPS;
	VECTOR vec = VAdd(target_pos, VScale(camera_pos, -1.0f));

	if (std::abs(VSize(vec)) > move_value)
	{
		vec = VScale(VNorm(vec), move_value);
	}

	camera_pos = VAdd(camera_pos, vec);

	fixation_pos = VAdd(fighter_pos, VScale(VAdd(fixation_pos, VScale(fighter_pos, -1.0f)), 1.0f - std::abs(fighter_motor->GetCurrentTurnValue())));

	camera->SetPosition(camera_pos);
	camera->SetTarget(fixation_pos);
}

// ターン時の注視点制御
void FighterCamera::TurnFixation()
{
	// カメラコンポーネントの取得
	Camera* camera = m_owner->GetComponent<Camera>();

	// 注視点設定
	unsigned int x = 0;
	unsigned int y = 0;

	camera->GetDispCenter(&x, &y);

	if (x > m_cameraParams.dispCenter.x)
	{
		x -= m_cameraParams.cameraFixationSpeed;
		if (x < m_cameraParams.dispCenter.x) { x = m_cameraParams.dispCenter.x; }
	}
	if (x < m_cameraParams.dispCenter.x)
	{
		x += m_cameraParams.cameraFixationSpeed;
		if (x > m_cameraParams.dispCenter.x) { x = m_cameraParams.dispCenter.x; }
	}

	if (y > m_cameraParams.dispCenter.y)
	{
		y -= m_cameraParams.cameraFixationSpeed;
		if (y < m_cameraParams.dispCenter.y) { y = m_cameraParams.dispCenter.y; }
	}
	if (y < m_cameraParams.dispCenter.y)
	{
		y += m_cameraParams.cameraFixationSpeed;
		if (y > m_cameraParams.dispCenter.y) { y = m_cameraParams.dispCenter.y; }
	}

	camera->SetDispCenter(x, y);
}

// きりもみ時のカメラ
void FighterCamera::SpinningDive(float correction_value)
{
	// カメラコンポーネントと座標の取得
	Camera* camera = m_owner->GetComponent<Camera>();
	VECTOR camera_pos = camera->GetPosition();

	// 自機のコンポーネントの取得
	Transform* fighter_tr = p_myFighter->GetComponent<Transform>();

	// 自機の座標の取得
	VECTOR fighter_pos = fighter_tr->GetPosition();

	camera->SetPosition(VGet(camera_pos.x, fighter_pos.y + correction_value, camera_pos.z));
	camera->SetTarget(fighter_pos);
}

// 指定位置まで移動するカメラ
bool FighterCamera::ChaseCamera()
{
	// コンポーネントの取得
	Camera* my_camera = m_owner->GetComponent<Camera>();

	Transform* fighter_tr = p_myFighter->GetComponent<Transform>();
	PhysicsCollider* fighter_pc = p_myFighter->GetComponent<PhysicsCollider>();

	// 自機の座標と向きの取得
	VECTOR fighter_pos = fighter_tr->GetPosition();
	VECTOR fighter_forward = fighter_pc->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	// 注視点の設定
	VECTOR fixation_pos = VNorm(VGet(fighter_forward.x, 0, fighter_forward.z));
	fixation_pos = VAdd(VScale(fixation_pos, m_cameraParams.cameraFixationOffset), fighter_pos);

	// カメラ座標の設定
	VECTOR camera_pos = VNorm(VGet(-fighter_forward.x, 0, -fighter_forward.z));

	// カメラをロドリゲスの回転公式で自機正面が見えるよう位置調整
	VECTOR axis = fighter_pc->GetDirection(VGet(1.0f, 0.0f, 0.0f));

	float pitch_angle = 0.0f;

	float rad = -m_cameraParams.cameraDefaultPitchAngle * DX_PI_F / 180.0f;
	float c = std::cos(rad);
	float s = std::sin(rad);
	camera_pos = VAdd(VScale(camera_pos, c), VScale(VCross(axis, camera_pos), s));
	camera_pos = VAdd(VScale(camera_pos, m_cameraParams.cameraDistance), fixation_pos);

	VECTOR camera_vec = VSub(camera_pos, my_camera->GetPosition());
	camera_vec = VScale(camera_vec, 0.5f);

	camera_pos = VAdd(my_camera->GetPosition(), camera_vec);
	my_camera->SetPosition(camera_pos);

	VECTOR fixation_vec = VSub(fixation_pos, my_camera->GetTarget());
	fixation_vec = VScale(fixation_vec, 0.5f);

	fixation_pos = VAdd(my_camera->GetTarget(), fixation_vec);
	my_camera->SetTarget(fixation_pos);

	SetMyDispCenter(0, 0);

	return false;
}

// カメラを揺らす
void FighterCamera::ToShake(unsigned short power, unsigned short step)
{
	m_shakingStep = step;

	// 揺れのベクトルを生成
	m_shakingX = GetRand(1000);
	m_shakingY = GetRand(1000);
	float size = std::sqrtf((float)(m_shakingX * m_shakingX + m_shakingY * m_shakingY));
	m_shakingX = (short)(((float)m_shakingX / size) * (float)power);
	m_shakingY = (short)(((float)m_shakingY / size) * (float)power);
}

// 目標視野角設定
void FighterCamera::SetTargetFov(float target)
{
	m_targetFov = target;
}

// 目標視野角をデフォルトに設定
void FighterCamera::SetTargetFovDefault()
{
	m_targetFov = m_cameraParams.defaultFov;
}

// 目標視野角を最大に設定
void FighterCamera::SetTargetFovMax()
{
	m_targetFov = m_cameraParams.maxFov;
}

// 目標視野角を最小に設定
void FighterCamera::SetTargetFovMin()
{
	m_targetFov = m_cameraParams.minFov;
}

// カメラの揺れの更新
void FighterCamera::UpdateShaking()
{
	if (m_shakingStep == 0)
	{
		m_shakingX = 0;
		m_shakingY = 0;
		return;
	}
	else
	{
		--m_shakingStep;
		m_shakingX /= -2;
		m_shakingY /= -2;
	}
}

// 視野角の更新
void FighterCamera::UpdateFov()
{
	if (m_fov < m_targetFov)
	{
		m_fov += (m_cameraParams.fovSpeed / Screen::FPS);

		if (m_fov > m_targetFov)
		{
			m_fov = m_targetFov;
		}
	}
	else if (m_fov > m_targetFov)
	{
		m_fov -= (m_cameraParams.fovSpeed / Screen::FPS);

		if (m_fov < m_targetFov)
		{
			m_fov = m_targetFov;
		}
	}

	Camera* camera = m_owner->GetComponent<Camera>();
	camera->SetFOV(m_fov);
}

// 画面中心の設定
void FighterCamera::SetMyDispCenter(int x, int y)
{
	Camera* camera = m_owner->GetComponent<Camera>();
	camera->SetDispCenter(m_cameraParams.dispCenter.x + x + m_shakingX, m_cameraParams.dispCenter.y + y + m_shakingY);
}
