#pragma once
#include"../../Actor/Actor.h"
#include"../../Component/Component.h"
#include"../../Component/ComponentUpdateOrder.h"
#include"../../Component/Input.h"
#include"../../Scene/SceneBase.h"

class TitleButtonManager : public Component
{
public:
	TitleButtonManager(Actor* owner,SceneBase* base,Actor* start,Actor* end)
		:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour))
	{
		m_sb = base;
		m_startButton = start;
		m_endButton = end;
	};

	void Update()override;

	enum TitleButtonType
	{
		Start,      // ゲームスタート
		End,        // ゲームエンド
		Count,      // ボタンの数
	};

	// 最初はスタートボタンを選んでいる
	unsigned short m_currentButton = Start;

private:
	SceneBase* m_sb;

	// シーン上に存在するスタートとエンドボタンのポインタ
	Actor* m_startButton;
	Actor* m_endButton;
};