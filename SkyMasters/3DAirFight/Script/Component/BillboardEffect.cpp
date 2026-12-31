// ライブラリ・ヘッダ
#include "DxLib.h"

#include "BillboardEffect.h"
#include "Actor/Actor.h"
#include "Transform.h"

// コンストラクタ
BillboardEffect::BillboardEffect(Actor* owner, VECTOR pos, std::vector<int>& handles)
	: Billboard(owner), m_graphHandles(handles)
{
	// トランスフォームのアタッチ
	if (owner->GetComponent<Transform>() == nullptr)
	{
		Transform* tr = new Transform(owner);
		tr->SetPosition(pos);
	}

	// 基準時間の設定
	m_standardTime = GetNowCount();
	SetGrphHandle(handles.at(0));
}

// 更新
void BillboardEffect::Update()
{
	int now_cnt = GetNowCount();
	if (now_cnt >= m_standardTime + m_stepTime)
	{
		m_standardTime = now_cnt;
		++m_animationStep;

		// アニメーション終了で自身を破棄
		if (m_animationStep >= m_graphHandles.size())
		{
			m_owner->SetState(Actor::EDead);
			return;
		}

		SetGrphHandle(m_graphHandles.at(m_animationStep));
	}

	// 描画更新
	Billboard::Update();
}

// 1ステップの時間設定
void BillboardEffect::SetStepTime(unsigned int ms)
{
	m_stepTime = ms;
}
