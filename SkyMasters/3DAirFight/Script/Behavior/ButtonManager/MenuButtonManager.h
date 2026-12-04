#pragma once

#include"../../Actor/Actor.h"
#include"../../Component/Component.h"
#include"../../Component/ComponentUpdateOrder.h"
#include"../../Component/Input.h"
#include"../../Scene/SceneBase.h"

#include<array>

class MenuButtonManager : public Component
{
public:
	MenuButtonManager(Actor* owner, SceneBase* base,std::array<Actor*,4>button)
		:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour)) {
		m_sb = base;
		m_button = button;
	};

	void Update()override;

	// 遊ぶ人数をセット
	void SetPlayerNum(short num);

	// 遊ぶ人数をゲット
	int GetPlayerNum();

	enum MenuButtonType
	{
		One,
		Two,
		Three,
		Four,
		Count,
	};

	unsigned short m_currentButton = One;

	// 決定とキャンセルのどちらをおしたか
	bool m_ok = true;

	// 現在選んでいるボタン
	short m_id = -1;

private:
	SceneBase* m_sb;

	// メニューシーンに存在する遊ぶ人数のボタン
	std::array<Actor*, 4>m_button;

	// 遊ぶ人数
	short m_playerNum = -1;
};