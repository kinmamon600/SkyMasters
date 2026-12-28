#include "GameManager.h"

// 選んだ機体のIDをセット
void GameManager::SetFighterPartsID(unsigned short num, const FighterPartsID& id)
{
    m_fighterPartsID[num] = id;
}

FighterPartsID GameManager::GetFighterPartsID(unsigned short num) const
{
    return m_fighterPartsID[num];
}

void GameManager::SetPlayerNum(short num)
{
    m_playerNum = num;
}

int GameManager::GetPlayerNum()
{
    return m_playerNum;
}

// プレイヤーの勝敗をセット
void GameManager::SetPlayerWin(bool win)
{
    m_win = win;
}

// プレイヤーの勝敗をゲット
bool GameManager::GetPlayerWin()
{
    return m_win;
}

// プレイモードをセット
void GameManager::SetPlayMode(PlayMode mode)
{
    m_playMode = mode;
}

// プレイモードをゲット
PlayMode GameManager::GetPlayMode()
{
    return m_playMode;
}