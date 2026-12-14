#ifndef _BILLBOARD_H
#define _BILLBOARD_H

// ライブラリ・ヘッダ
#include "Component.h"
#include "ComponentUpdateOrder.h"

/// <summary>
/// ビルボード
/// </summary>
class Billboard : public Component
{
public:
	// コンストラクタ
	Billboard(Actor* owner)
		: Component(owner, static_cast<int>(ComponentUpdateOrder::Billboard)) {}

	// デストラクタ
	~Billboard(){}

	// 更新
	void Update() override;

	// 画像ハンドルのセット
	void SetGrphHandle(int handle);

	// 表示・非表示切り替え
	void SetIsVisible(bool isVisible);

	// サイズ設定
	void SetSize(float size);

private:
	// 画像ハンドル
	int m_graphHandle = -1;

	// 表示・非表示フラグ
	bool m_isVisible = true;

	// 表示サイズ
	float m_size = 1.0f;

	// 画像の描画
	void Draw();
};

#endif