// ライブラリ・ヘッダ
#include "SceneBase.h"

// シーン遷移するかの取得
bool SceneBase::IsSceneChangeRequested() const
{
	return m_sceneChangeRequested;
}

// シーンの切り替えリクエスト
void SceneBase::RequestSceneChange()
{
	m_sceneChangeRequested = true;
}
