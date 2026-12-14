#ifndef _TESTMOVER_H
#define _TESTMOVER_H

// ライブラリ・ヘッダ
#include "Actor/Actor.h"
#include "Behavior/MonoBehavior.h"
#include "Component/Transform.h"
#include "Component/Camera.h"
#include "Component/Input.h"

/// <summary>
/// テスト用の移動制御クラス(カメラ用)
/// </summary>
class TestMover : public MonoBehavior
{
public:
	// コンストラクタ
	TestMover(Actor* owner, float spd);

	// デストラクタ
	~TestMover(){}

	// 更新
	void Update() override;

private:
	// 移動速度
	float m_speed;
};

// コンストラクタ
TestMover::TestMover(Actor* owner, float spd)
	: MonoBehavior(owner), m_speed(spd)
{
	Input* input = owner->GetComponent<Input>();

	if (input == nullptr)
	{
		input = new Input(owner);
		owner->AddComponent(input);
	}
}

// 更新
void TestMover::Update()
{
	Input* input = m_owner->GetComponent<Input>();
	Camera* cam = m_owner->GetComponent<Camera>();

	VECTOR vec = VGet(input->GetAnalog(Input::Analog::LX), input->GetAnalog(Input::Analog::RY), input->GetAnalog(Input::Analog::LY));
	vec = VScale(vec, m_speed / 1000.0f);

	//vec.y = (float)((int)(input->GetButton(Input::R)) - (int)(input->GetButton(Input::L))) * m_speed;

	vec = VAdd(vec, cam->GetPosition());

	//vec.y = 5.0f;

	cam->SetPosition(vec);
}

#endif