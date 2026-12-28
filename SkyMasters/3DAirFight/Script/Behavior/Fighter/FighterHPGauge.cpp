// ライブラリ・ヘッダ
#include "FighterHPGauge.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"
#include "Component/SpriteRenderer.h"

// コンストラクタ
FighterHPGauge::FighterHPGauge(Actor* owner, int gauge_handle, int frame_handle)
	: MonoBehavior(owner)
{
	// ゲージの設定
	new Transform(owner);

	SpriteRenderer* gauge_renderer = new SpriteRenderer(owner);
	gauge_renderer->SetGrphHandle(gauge_handle);

	// フレームの設定
	p_flameActor = new Actor(owner->GetGame());
	new Transform(p_flameActor);
	SpriteRenderer* frame_renderer = new SpriteRenderer(p_flameActor);
	frame_renderer->SetGrphHandle(frame_handle);

	int gauge_y = 0;
	GetGraphSize(gauge_handle, &m_gaugeImgWidth, &gauge_y);
}

// 位置設定
void FighterHPGauge::SetPosition(VECTOR pos)
{
	Transform* gauge_tr = m_owner->GetComponent<Transform>();
	Transform* frame_tr = p_flameActor->GetComponent<Transform>();

	m_gaugeDefaultX = pos.x + m_offsetPosition.x;
	gauge_tr->SetPosition(VGet(m_gaugeDefaultX, pos.y + m_offsetPosition.y, 0.0f));
	frame_tr->SetPosition(VGet(m_gaugeDefaultX, pos.y + m_offsetPosition.y, 0.0f));
}

// HPゲージの更新
void FighterHPGauge::UpdateHPGauge(float ratio)
{
	Transform* tr = m_owner->GetComponent<Transform>();
	tr->SetScale(VGet(ratio, 1.0f, 0.0f));
	VECTOR pos = tr->GetPosition();
	tr->SetPosition(VGet(m_gaugeDefaultX - ((float)m_gaugeImgWidth * (1.0f - ratio)) / 2.0f, pos.y, 0.0f));
}
