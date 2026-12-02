#include "GameManager.h"

void GameManager::SetFighterPartsID(const FighterPartsID& id)
{
    m_fighterPartsID = id;
}

FighterPartsID GameManager::GetFighterPartsID() const
{
    return m_fighterPartsID;
}

void GameManager::SetPlayerNum(short num)
{
    m_playerNum = num;
}

int GameManager::GetPlayerNum()
{
    return m_playerNum;
}