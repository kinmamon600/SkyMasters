#include"Image.h"
#include"../ComponentUpdateOrder.h"
#include"Actor/Actor.h"
#include"../Transform.h" 

Image::Image(Actor* owner, Canvas* canvas)
	:Component(owner, static_cast<int>(ComponentUpdateOrder::Image)) 
{
	m_canvas = canvas;
}

// 画像の描画
void Image::Draw()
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

// 画像ハンドルのセット
void Image::SetGrphHandle(int handle)
{
	m_graphHandle = handle;
}

// 表示・非表示設定
void Image::SetIsVisible(bool isVisible)
{
	m_isVisible = isVisible;
}

// 更新
void Image::Update()
{
	if (m_isVisible)
	{
		Draw();
	}
}
