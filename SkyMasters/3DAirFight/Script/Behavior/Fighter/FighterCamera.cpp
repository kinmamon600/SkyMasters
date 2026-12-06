// ライブラリ・ヘッダ
#include <cmath>

#include "FighterCamera.h"
#include "Actor/Actor.h"
#include "Component/Camera.h"
#include "Component/Transform.h"
#include "Component/PhysicsCollider.h"

// 更新
void FighterCamera::Update()
{
	// 揺れの更新
	UpdateShaking();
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
	VECTOR axis = VGet(fighter_forward.z, 0, -fighter_forward.x);
	float rad = ((-m_cameraParams.cameraDefaultPitchAngle * (1.0f - abs(y_value))) + m_cameraParams.cameraPitchAngle * y_value) * DX_PI_F / 180.0f;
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

	SetMyDispCenter((int)(x_value * m_cameraParams.cameraCenterAreaX), (int)(y_value * m_cameraParams.cameraCenterAreaY));
}

// カメラを揺らす
void FighterCamera::ToShake(short power, short step)
{
	m_shakingStep = step;

	// 揺れのベクトルを生成
	m_shakingX = GetRand(1000);
	m_shakingY = GetRand(1000);
	float size = std::sqrtf((float)(m_shakingX * m_shakingX + m_shakingY * m_shakingY));
	m_shakingX = (short)(((float)m_shakingX / size) * (float)power);
	m_shakingY = (short)(((float)m_shakingY / size) * (float)power);
}

// 視野角の設定(-1.0 ~ 1.0)
void FighterCamera::SetTargetFovRatio(float ratio)
{
	Camera* camera = m_owner->GetComponent<Camera>();

	if (ratio > 0.0f)
	{
		if (ratio > 1.0f) { ratio = 1.0f; }

		camera->SetFOV(((m_cameraParams.maxFov - m_cameraParams.defaultFov) * ratio) + m_cameraParams.defaultFov);
	}
	else if (ratio < 0.0f)
	{
		if (ratio < -1.0f) { ratio = -1.0f; }

		camera->SetFOV(((m_cameraParams.minFov - m_cameraParams.defaultFov) * ratio) + m_cameraParams.defaultFov);
	}
	else
	{
		camera->SetFOV(m_cameraParams.defaultFov);
	}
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

// 画面中心の設定
void FighterCamera::SetMyDispCenter(unsigned int x, unsigned int y)
{
	Camera* camera = m_owner->GetComponent<Camera>();
	camera->SetDispCenter(m_cameraParams.dispCenter.x + x + m_shakingX, m_cameraParams.dispCenter.y + y + m_shakingY);
}
