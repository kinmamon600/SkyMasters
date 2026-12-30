#include <algorithm>
#include <cmath>
#include "HomingBullet.h"
#include "World/WorldSettings.h"
#include "Component/Transform.h"
#include "Screen/Screen.h"
#include "Actor/Actor.h"
#include "Component/PhysicsColliderSphere.h"
#include "Component/PhysicsColliderCylinder.h"
#include "Game/Game.h"
#include "Game/ObserverManager/EventList.h"


// コンストラクタ
HomingBullet::HomingBullet(Actor* owner, BulletParameters prm, Actor* target)
	:Bullet(owner, prm), m_target(target){}

// 速度の更新
void HomingBullet::UpdateVelocity()
{
    if (m_target == nullptr)
    {
        return;
    }

    Transform* bulletTr = m_owner->GetComponent<Transform>();
    Transform* targetTr = m_target->GetComponent<Transform>();

    if (bulletTr == nullptr || targetTr == nullptr)
    {
        return;
    }

    // 現在の速度方向
    VECTOR currentDir = VNorm(m_params.velocity);

    // ターゲットへの方向
    VECTOR toTarget = VSub(
        targetTr->GetPosition(),
        bulletTr->GetPosition()
    );

    if (VSize(toTarget) < 0.001f)
    {
        return;
    }

    // ターゲットへのベクトル
    VECTOR targetDir = VNorm(toTarget);

    // 方向ベクトルの内積
    float dot = currentDir.x * targetDir.x
        + currentDir.y * targetDir.y
        + currentDir.z * targetDir.z;

    // acosの範囲を制限
    dot = (std::max)(-1.0f, (std::min)(1.0f, dot));

    // 現在の方向と目標方向の角度
    float angle = std::acos(dot);

    // 最大回転角度（ラジアン）
    float maxAngle = m_maxTurnAngle * DX_PI_F / 180.0f;

    // すでに目標方向に向いている場合
    if (angle < 0.0001f)
    {
        return;
    }

    // 今回回転する角度
    float rotateAngle = (std::min)(angle, maxAngle);

    // 回転軸（外積）
    VECTOR axis = VGet(
        currentDir.y * targetDir.z - currentDir.z * targetDir.y,
        currentDir.z * targetDir.x - currentDir.x * targetDir.z,
        currentDir.x * targetDir.y - currentDir.y * targetDir.x
    );

    // 180度反対方向など、外積が0になる場合
    if (VSize(axis) < 0.0001f)
    {
        axis = VGet(
            currentDir.y,
            -currentDir.x,
            0.0f
        );

        if (VSize(axis) < 0.0001f)
        {
            axis = VGet(1.0f, 0.0f, 0.0f);
        }
    }

    axis = VNorm(axis);

    // ロドリゲスの回転公式
    float c = std::cos(rotateAngle);
    float s = std::sin(rotateAngle);

    VECTOR cross = VGet(
        axis.y * currentDir.z - axis.z * currentDir.y,
        axis.z * currentDir.x - axis.x * currentDir.z,
        axis.x * currentDir.y - axis.y * currentDir.x
    );

    float d = axis.x * currentDir.x
        + axis.y * currentDir.y
        + axis.z * currentDir.z;

    VECTOR newDir = VGet(
        currentDir.x * c + cross.x * s + axis.x * d * (1.0f - c),
        currentDir.y * c + cross.y * s + axis.y * d * (1.0f - c),
        currentDir.z * c + cross.z * s + axis.z * d * (1.0f - c)
    );

    // 元の速度を維持
    float speed = VSize(m_params.velocity);

    // 移動ベクトルを更新
    m_params.velocity = VScale(VNorm(newDir), speed);

    // モデルの向きを進行方向に合わせる
    UpdateRotation(newDir);
}

// 角度の更新
void HomingBullet::UpdateRotation(VECTOR direction)
{
    Transform* tr = m_owner->GetComponent<Transform>();

    if (tr == nullptr)
    {
        return;
    }

    // 進行方向から回転角度を計算
    float yaw = atan2f(-direction.x, -direction.z);

    float pitch = atan2f(
        direction.y,
        sqrtf(direction.x * direction.x +
            direction.z * direction.z)
    );

    // 回転を設定
    tr->SetRotation(VGet(pitch, yaw, 0.0f));
}

// 一フレームに回転できる角度をセット
void HomingBullet::SetMaxTurnAngle(float angle)
{
    m_maxTurnAngle = angle;
}