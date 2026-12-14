// ライブラリ・ヘッダ
#include "Billboard.h"
#include "Transform.h"
#include "Actor/Actor.h"

// 更新
void Billboard::Update()
{
	if (m_isVisible)
	{
		Draw();
	}
}

// 画像ハンドルのセット
void Billboard::SetGrphHandle(int handle)
{
	m_graphHandle = handle;
}

// 表示・非表示切り替え
void Billboard::SetIsVisible(bool isVisible)
{
	m_isVisible = isVisible;
}

// サイズ設定
void Billboard::SetSize(float size)
{
	m_size = size;
}

// 画像の描画
void Billboard::Draw()
{
	// 画像ハンドルが無ければ処理終了
	if (m_graphHandle == -1) { return; }

	// トランスフォーム取得
	// 無ければ処理終了
	Transform* tr = m_owner->GetComponent<Transform>();
	if (tr == nullptr) { return; }

	// ビルボード表示
	// 中心位置は画像中心
	DrawBillboard3D(tr->GetPosition(), 0.5f, 0.5f, m_size, tr->GetRotation().z, m_graphHandle, TRUE);
}
