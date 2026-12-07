#include "SpriteRenderer.h"
#include"Transform.h"
#include"../Actor/Actor.h"


SpriteRenderer::~SpriteRenderer() 
{
	//printfDx("UIのデストラクタ呼ばれたよ\n");
	DeleteGraph(m_graphHandle);
}

void SpriteRenderer::SetGrphHandle(int handle)
{
	m_graphHandle = handle;
}

// 更新
void SpriteRenderer::Update()
{
	if (m_isVisible)
	{
		Draw();
	}
}

// 画像の描画
void SpriteRenderer::Draw()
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


void SpriteRenderer::SetIsVisible(bool isVisible)
{
	m_isVisible = isVisible;
}