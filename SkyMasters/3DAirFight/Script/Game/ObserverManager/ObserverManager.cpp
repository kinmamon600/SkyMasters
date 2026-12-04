// ライブラリ・ヘッダ
#include "ObserverManager.h"
#include "../../Behavior/MonoBehavior.h"
#include "EventList.h"

// ビヘイビアの追加
void ObserverManager::AddMonoBehavior(MonoBehavior* behavior)
{
	p_monoBehaviors.push_back(behavior);
}

// ビヘイビアの削除
void ObserverManager::RemoveMonoBehavior(MonoBehavior* behavior)
{
	auto iter = std::find(p_monoBehaviors.begin(), p_monoBehaviors.end(), behavior);
	if (iter != p_monoBehaviors.end())
	{
		p_monoBehaviors.erase(iter);
	}
}

// ビヘイビアに通知する
void ObserverManager::Notify(EventList event)
{
	for (MonoBehavior* behavior : p_monoBehaviors)
	{
		behavior->OnNotify(event);
	}
}
