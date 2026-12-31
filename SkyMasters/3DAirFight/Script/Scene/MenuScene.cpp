#include "DxLib.h"

#include "MenuScene.h"
#include "SceneManager.h"
#include "Actor/Actor.h"
#include "Input/InputManager.h"
#include "Game/GameManager.h"
#include "Screen/Screen.h"
#include "Component/Transform.h"
#include "Component/Sound.h"
#include "Component/BackgroundRenderer.h"
#include "Component/Input.h"
#include "Component/Camera.h"
#include "Component/Canvas/Canvas.h"
#include "Component/Canvas/Button.h"
#include "Component/Canvas/Image.h"
#include "Behavior/ButtonManager/MenuButtonManager.h"

bool MenuScene::Load()
{
	// 画像の読み込み
	m_buttonHandle[0] = LoadGraph("../Sprites/UI_1P.png");
	m_buttonHandle[1] = LoadGraph("../Sprites/UI_2P.png");
	m_buttonHandle[2] = LoadGraph("../Sprites/UI_3P.png");
	m_buttonHandle[3] = LoadGraph("../Sprites/UI_4P.png");
	m_backgroundHandle = LoadGraph("../Sprites/Title_Background.png");
	m_selectLogoHandle = LoadGraph("../Sprites/UI_SelectPlayers.png");
	m_operatingInstructionsHandle = LoadGraph("../Sprites/UI_OperatingInstructions_Menu.png");

	return true;
}

void MenuScene::Initialize()
{
	// カメラ
	Actor* camera = new Actor(p_sceneManager->GetGame());
	Camera* cameraComp = new Camera(camera);

	Actor* can = new Actor(p_sceneManager->GetGame());
	Canvas* canvas = new Canvas(can,0,0, Screen::Width, Screen::Height);

	// ボタン
	std::array<Actor*, 4> button;
	for (short i = 0;i < 4;i++)
	{
		button[i] = new Actor(p_sceneManager->GetGame());
		Transform* tr = new Transform(button[i]);
		tr->SetPosition(VGet((Screen::Width / 5) * (i + 1), (Screen::Height / 3) * 2, 0.0f));
		Button* butComp = new Button(button[i],canvas);
		butComp->SetGrphHandle(m_buttonHandle[i]);
		new Input(button[i]);
	}

	// ボタンマネージャー
	m_buttonManager = std::make_unique<Actor>(p_sceneManager->GetGame());
	new MenuButtonManager(m_buttonManager.get(), this, button);
	new Input(m_buttonManager.get());
	new Sound(m_buttonManager.get());

	// セレクトロゴ
	Actor* select = new Actor(p_sceneManager->GetGame());
	Transform* selectTr = new Transform(select);
	selectTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 3, 0.0f));
	selectTr->SetScale(VGet(0.65f, 0.65f, 0.0f));
	Image* selectUI = new Image(select, canvas);
	selectUI->SetGrphHandle(m_selectLogoHandle);

	// 背景
	Actor* back = new Actor(p_sceneManager->GetGame());
	BackgroundRenderer* backComp = new BackgroundRenderer(back);
	backComp->SetGrphHandle(m_backgroundHandle);

	// 操作方法
	Actor* operatingInstructions = new Actor(p_sceneManager->GetGame());
	Image* operatingInstructionsImg = new Image(operatingInstructions, canvas);
	operatingInstructionsImg->SetGrphHandle(m_operatingInstructionsHandle);
	Transform* operatingInstructionsTr = new Transform(operatingInstructions);
	operatingInstructionsTr->SetPosition(VGet(Screen::Width / 2, Screen::Height + m_operatingInstructionsOffsetY, 0.0f));
}

void MenuScene::Execute()
{
	
}

SceneType MenuScene::Terminate()
{
	MenuButtonManager* bmComp = m_buttonManager->GetComponent<MenuButtonManager>();
	short playerNum = bmComp->GetPlayerNum();
	p_gameManager->SetPlayerNum(playerNum);

	// 入力モードをゲームに変更
	InputManager* inputM = p_sceneManager->GetGame()->GetInputManager();
	inputM->SetInputMode(InputManager::InputMode::Game);
	inputM->SetExpectedControllerNum(playerNum);

	if (bmComp->m_ok)
	{
		return SceneType::FighterPickScene;
	}
	else
	{
		return SceneType::TitleScene;
	}
}