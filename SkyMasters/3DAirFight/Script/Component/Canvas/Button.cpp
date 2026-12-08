#include"DxLib.h"
#include"Button.h"
#include"../Input.h"
#include"../Transform.h"
#include"../../Actor/Actor.h"

Button::Button(Actor* owner, Canvas* canvas)
	:Component(owner, static_cast<int>(ComponentUpdateOrder::Button))
{
	m_canvas = canvas;
}

// 更新
void Button::Update()
{
	if (m_isVisible)
	{
		Draw();
	}

	// 選ばれていたら
	if (m_isSelected)
	{
		Input* inp = m_owner->GetComponent<Input>();
		// 決定を押されたとき
		if (inp->GetButtonDown(Input::Button::EAST))
		{
			m_func();
		}

	}
}

// 描画
void Button::Draw()
{
	if (m_graphHandle == -1)
	{
		return;
	}

	Transform* tr = m_owner->GetComponent<Transform>();

	if (tr == nullptr)
	{
		return;
	}

	VECTOR pos = tr->GetPosition();
	VECTOR rote = tr->GetRotation();
	VECTOR scale = tr->GetScale();

	double angle = rote.z * DX_PI / 180.0;

	int sizeXBuf = 0;
	int sizeYBuf = 0;

	GetGraphSize(m_graphHandle, &sizeXBuf, &sizeYBuf);

	auto ter = m_canvas->GetTerritory();

	// 描画領域内のときだけ描画
	if (ter.m_x <= pos.x + ter.m_x && ter.m_x + ter.m_w >= pos.x + ter.m_x && ter.m_y <= pos.y + ter.m_y && ter.m_y + ter.m_h >= pos.y + ter.m_y)
	{
		DrawRotaGraph3(pos.x + ter.m_x, pos.y + ter.m_y, sizeXBuf / 2, sizeYBuf / 2, scale.x, scale.y, angle, m_graphHandle, TRUE, FALSE);
	}
}

// 関数をセット
void Button::SetFunc(std::function<void()> func)
{
	m_func = func;
}

// 画像ハンドルのセット
void Button::SetGrphHandle(int handle)
{
	m_graphHandle = handle;
}

// 表示・非表示設定
void Button::SetIsVisible(bool isVisible)
{
	m_isVisible = isVisible;
}

void Button::SetSelected(bool selected)
{
	m_isSelected = selected;
}