#ifndef _OBSERVERMANAGER_H
#define _OBSERVERMANAGER_H

// ライブラリ・ヘッダ
#include <vector>

// 前方宣言
class MonoBehavior;
enum class EventList;

/// <summary>
/// 通知管理クラス
/// </summary>
class ObserverManager
{
public:
	// コンストラクタ
	ObserverManager(){}

	// デストラクタ
	~ObserverManager(){}

	// ビヘイビアの追加
	void AddMonoBehavior(MonoBehavior* behavior);

	// ビヘイビアの削除
	void RemoveMonoBehavior(MonoBehavior* behavior);

	// ビヘイビアに通知する
	void Notify(EventList event);

private:
	// ビヘイビアの配列
	std::vector<MonoBehavior*> p_monoBehaviors = {};
};

#endif