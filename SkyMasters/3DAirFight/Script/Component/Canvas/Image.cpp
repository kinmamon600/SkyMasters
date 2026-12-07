#include"Image.h"
#include"../../Actor/Actor.h"
#include"../Transform.h" 

Image::Image(Actor* owner, Canvas* canvas)
	:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour)) 
{
	m_canvas = canvas;
}

// 更新
void Image::Update()
{
	if (m_isVisible)
	{
		Draw();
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

	DrawRotaGraph3(pos.x, pos.y, sizeXBuf / 2, sizeYBuf / 2, scale.x, scale.y, angle, m_graphHandle, TRUE, FALSE);

}