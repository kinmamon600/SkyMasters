#pragma once

#include"../Component.h"
#include"../ComponentUpdateOrder.h"
#include"Canvas.h"

class Image : public Component
{
public:
    Image(Actor* owner, Canvas* canvas);

	~Image()override{}

    // 更新
    void Update()override;

    // 画像ハンドルのセット
    void SetGrphHandle(int handle);

    // 表示・非表示設定
    void SetIsVisible(bool isVisible);

private:

    // 親キャンバス
    Canvas* m_canvas;

    // 画像ハンドル
    int m_graphHandle = -1;

    // 透明度


    // 表示・非表示フラグ
    bool m_isVisible = true;

    // 画像の描画
    void Draw();
};