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

private:
	FighterPartsID m_fighterPartsID[4];
	FighterData m_bodyData;
	FighterData m_wingData;
	FighterData m_diffData;

	short m_playerNum = -1;
};
