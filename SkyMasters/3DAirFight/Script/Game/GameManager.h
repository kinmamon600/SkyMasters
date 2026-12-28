#pragma once
#include"../Loader/FighterPartsID.h"
#include"../Loader/FighterData.h"

class GameManager
{
public:
	GameManager(){}

	~GameManager() {}

	// 選んだ機体のIDをセット
	void SetFighterPartsID(unsigned short num, const FighterPartsID& id);

	// 選んだ機体のIDをゲット
	FighterPartsID GetFighterPartsID(unsigned short num) const;

	// プレイヤーの人数を渡す
	void SetPlayerNum(short num);

	// プレイヤーの人数をもらう
	int GetPlayerNum();

	// プレイヤーの勝敗をセット
	void SetPlayerWin(bool win);

	// プレイヤーの勝敗をゲット
	bool GetPlayerWin();

private:
	FighterPartsID m_fighterPartsID[4];
	FighterData m_bodyData;
	FighterData m_wingData;
	FighterData m_diffData;

	// プレイヤーの人数
	short m_playerNum = -1;

	// 勝敗
	bool m_win = false;
};
