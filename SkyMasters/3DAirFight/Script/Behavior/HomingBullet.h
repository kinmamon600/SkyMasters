#pragma once

#include"Bullet.h"
#include"Behavior/BulletParameters.h"

class HomingBullet : public Bullet
{
public:
	HomingBullet(Actor* owner, BulletParameters prm, Actor* target);

	~HomingBullet(){}

	// 速度の更新
	void UpdateVelocity()override;

	// 一フレームに回転できる角度をセット
	void SetMaxTurnAngle(float angle);

private:
	// 追跡対象
	Actor* m_target;

	// 一フレームに回転できる角度
	float m_maxTurnAngle = 2.0f;

	// 角度の更新
	void UpdateRotation(VECTOR direction);
};