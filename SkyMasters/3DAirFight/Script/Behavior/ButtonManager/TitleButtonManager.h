#pragma once
#include"Behavior/MonoBehavior.h"

class Actor;
class SceneBase;
class GameManager;

class TitleButtonManager : public MonoBehavior
{
public:
	TitleButtonManager(Actor* owner, SceneBase* base, GameManager* gm, Actor* start, Actor* boss, Actor* end);

	// 更新
	void Update()override;

	// スタートボタンを押したときの処理
	void StartButton();

	// ボスボタンを押したときの処理
	void BossButton();

	// エンドボタンを押したときの処理
	void EndButton();

	enum TitleButtonType
	{
		Start,      // ゲームスタート
		Boss,
		End,        // ゲームエンド
		Count,      // ボタンの数
	};

	// 最初はスタートボタンを選んでいる
	unsigned short m_currentButton = Start;

private:
	SceneBase* m_sb;

	GameManager* m_gm;

	// シーン上に存在するボタンのポインタ
	Actor* m_startButton;
	Actor* m_bossButton;
	Actor* m_endButton;
};