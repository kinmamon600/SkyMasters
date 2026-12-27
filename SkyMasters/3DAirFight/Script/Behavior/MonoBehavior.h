#ifndef _MONOBEHAVIOR_H
#define _MONOBEHAVIOR_H

// ライブラリ・ヘッダ
#include<vector>

#include<DxLib.h>
#include"../Component/Component.h"
#include"../Component/ComponentUpdateOrder.h"
#include"../Game/ObserverManager/EventList.h"

// 前方宣言
class Actor;

/// <summary>
/// ビヘイビア
/// UnityのMonoBehaviorScriptに該当するクラスの基底クラス
/// </summary>
class MonoBehavior : public Component
{
public:
	// コンストラクタ
	MonoBehavior(Actor* owner);

	// デストラクタ
	virtual ~MonoBehavior();

	// コライダーがアタッチされている時、接触を判定する
	void CheckContact();

	// 通知を受け取る
	virtual void OnNotify(EventList event) {};

protected:
	// コライダーがアタッチされている時、接触時に呼ばれる
	virtual void IsContact(Actor* other) {};

	// 通知を送信する
	void Notify(EventList event);

	// レイを発射する
	Actor* RayCast(const VECTOR& start, const VECTOR& direction);
};

#endif