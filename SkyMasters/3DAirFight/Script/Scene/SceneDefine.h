#ifndef _SCENEDEFINE_H
#define _SCENEDEFINE_H

enum class SceneType
{
    TitleScene,
    MenuScene,
    FighterPickScene,
    GameScene,
    Exit,
};

enum class SceneStep
{
    Create,
    Load,
    Initialize,
    Execute,
    Terminate,
};

#endif