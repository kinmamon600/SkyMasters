#ifndef _DETECTOR_H
#define _DETECTOR_H

// ライブラリ・ヘッダ
#include <functional>
#include "MonoBehavior.h"
#include "Actor/Actor.h"

/// <summary>
/// 検知者
/// </summary>
class Detector : public MonoBehavior
{
public:
	// コンストラクタ
	Detector(Actor* owner, float radius, ActorLayer target, std::function<void(Actor*)> func, Component* parent);

	// デストラクタ
	~Detector() {};

	// 更新
	void Update() override;
	
	// 親アクターの死を伝える
	void KillParent();

private:
	// 検知対象のレイヤー
	ActorLayer m_targetLayer;

	Component* m_parent;

	// 検知時に呼び出される関数のポインタ
	std::function<void(Actor*)> p_func;

	// コライダーがアタッチされている時、接触時に呼ばれる
	void IsContact(Actor* other) override;
};

#endif