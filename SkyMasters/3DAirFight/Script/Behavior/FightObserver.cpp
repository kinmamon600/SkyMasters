// ライブラリ・ヘッダ
#include "FightObserver.h"
#include "../Scene/SceneBase.h"
#include "Game/GameManager.h"

// 通知を受け取る
void FightObserver::OnNotify(EventList event)
{
	// イベントによって分岐
	switch (event)
	{
	case EventList::FighterDead:
		--m_alivePlayersNum;

		// 全機撃墜されたらゲームオーバー
		if (m_alivePlayersNum == 0)
		{
			//printfDx("ゲームオーバー\n");
			p_gameManager->SetPlayerWin(false);
			p_scene->RequestSceneChange();
		}
		break;

	case EventList::EnemyDead:
		++m_defeatedEnemiesNum;

		// 全機撃墜でクリア
		if (m_defeatedEnemiesNum == m_defeatEnemiesNum)
		{
			//printfDx("クリア！\n");
			p_gameManager->SetPlayerWin(true);
			p_scene->RequestSceneChange();
		}
		break;

	default:
		break;
	}
}
