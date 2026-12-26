// ライブラリ・ヘッダ
#include "LockOnIcon.h"
#include "Screen/Screen.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"
#include "Component/SpriteRenderer.h"

// コンストラクタ
LockOnIcon::LockOnIcon(Actor* owner, int icon_handle, VECTOR pos)
	: MonoBehavior(owner)
{
	Transform* tr = new Transform(owner);
	tr->SetPosition(pos);
	tr->SetScale(m_iconScale);
	m_targetPos = pos;

	SpriteRenderer* spr = new SpriteRenderer(owner);
	spr->SetGrphHandle(icon_handle);
}

// 更新
void LockOnIcon::Update()
{
	Transform* tr = m_owner->GetComponent<Transform>();
	tr->SetPosition(m_targetPos);
}

// ターゲット座標の設定
void LockOnIcon::SetTarget(VECTOR& target)
{
	m_targetPos = target;
	m_targetPos.z = 0.0f;
}

// 表示状態の変更
void LockOnIcon::ChangeDisp(bool disp)
{
	SpriteRenderer* spr = m_owner->GetComponent<SpriteRenderer>();
	spr->SetIsVisible(disp);
}
