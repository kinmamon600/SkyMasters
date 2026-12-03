#pragma once
#include"../Loader/FighterPartsID.h"
#include"../Loader/FighterData.h"

class GameManager
{
public:
	GameManager(){}

	~GameManager() {}

	void SetFighterPartsID(const FighterPartsID& id);

	FighterPartsID GetFighterPartsID()const;

	// プレイヤーの人数を渡す
	void SetPlayerNum(short num);

	// プレイヤーの人数をもらう
	int GetPlayerNum();

private:
	FighterPartsID m_fighterPartsID;
	FighterData m_bodyData;
	FighterData m_wingData;
	FighterData m_diffData;

	short m_playerNum = -1;
};
