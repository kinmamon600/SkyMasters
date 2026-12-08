#pragma once
#include <functional>

#include"../Component.h"
#include"../ComponentUpdateOrder.h"
#include"Canvas.h"

class Button : public Component
{
public:
	Button(Actor* owner, Canvas* canvas);

	~Button()override {};

    // 更新
    void Update()override;

    // 関数をセット
    void SetFunc(std::function<void()> func);

    // 画像ハンドルのセット
    void SetGrphHandle(int handle);

    // 表示・非表示設定
    void SetIsVisible(bool isVisible);

    // このボタンを選択中か
    void SetSelected(bool select);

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

    // 実行したい関数
	std::function<void()> m_func;

    // このボタンを選択中か
    bool m_isSelected = false;
};
