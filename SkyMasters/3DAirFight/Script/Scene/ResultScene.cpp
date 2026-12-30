#include"DxLib.h"

#include "ResultScene.h"
#include "SceneManager.h"
#include "Game/GameManager.h"
#include "Actor/Actor.h"
#include "Component/Camera.h"
#include "Component/Transform.h"
#include "Component/Input.h"
#include "Component/Sound.h"
#include "Component/BackgroundRenderer.h"
#include "Component/Canvas/Canvas.h"
#include "Component/Canvas/Image.h"
#include "Behavior/ButtonManager/ResultButtonManager.h"

// 読み込み
bool ResultScene::Load()
{
	if (p_gameManager->GetPlayerWin())
	{
		m_logoHandle = LoadGraph("../Sprites/GameClear.png");
	}
	else
	{
		m_logoHandle = LoadGraph("../Sprites/GameOver.png");
	}

	m_backgroundHandle = LoadGraph("../Sprites/Title_Background.png");

	return true;
}

// 初期化
void ResultScene::Initialize()
{
	// カメラ
	Actor* cameraObj = new Actor(p_sceneManager->GetGame());
	new Camera(cameraObj);

	// キャンバス
	Actor* canvasObj = new Actor(p_sceneManager->GetGame());
	Canvas* canvas = new Canvas(canvasObj, 0, 0, Screen::Width, Screen::Height);

	// ロゴ
	Actor* logoObj = new Actor(p_sceneManager->GetGame());
	Image* logo = new Image(logoObj, canvas);
	logo->SetGrphHandle(m_logoHandle);
	Transform* logoTr = new Transform(logoObj);
	logoTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 2, 0.0f));

	// ボタンマネージャー
	Actor* bmObj = new Actor(p_sceneManager->GetGame());
	new Input(bmObj);
	new Sound(bmObj);
	new ResultButtonManager(bmObj, this);

	// 背景
	Actor* back = new Actor(p_sceneManager->GetGame());
	BackgroundRenderer* backComp = new BackgroundRenderer(back);
	backComp->SetGrphHandle(m_backgroundHandle);

	// BGM
	Actor* bgm = new Actor(p_sceneManager->GetGame());
	Sound* bgmComp = new Sound(bgm);
	bgmComp->PlayBGM(BGM::Title);
}

// 更新
void ResultScene::Execute()
{

}

// 終了
SceneType ResultScene::Terminate()
{
	return SceneType::TitleScene;
}