#include"DxLib.h"
#include"MenuScene.h"
#include"SceneManager.h"
#include"../Game/GameManager.h"
#include"../Screen/Screen.h"
#include"../Component/UIRenderer.h"
#include"../Component/Transform.h"
#include"../Component/Sound.h"
#include"../Component/BackgroundRenderer.h"
#include"../Component/Input.h"
#include"../Component/Camera.h"
<<<<<<< HEAD
#include"../Behavior/ButtonManager/MenuButtonManager.h"
=======
#include"../Component/ButtonManager/MenuButtonManager.h"
>>>>>>> keigon/Debug

bool MenuScene::Load()
{
	// 画像の読み込み
	for (short i = 0;i < 4;i++)
	{
		m_buttonHandle[i] = LoadGraph("../Sprites/Bom.png");
	}
	backgroundHandle = LoadGraph("../Sprites/Title_Background.png");
	titleHandle = LoadGraph("../Sprites/Title.png");

	return true;
}

void MenuScene::Initialize()
{
	//Actor* camera = new Actor(p_sceneManager->p_game);
	//Camera* cameraComp = new Camera(camera);

	// 背景
	Actor* back = new Actor(p_sceneManager->GetGame());
	BackgroundRenderer* backComp = new BackgroundRenderer(back);
	backComp->SetGrphHandle(backgroundHandle);

	// ボタン
	m_button = std::make_unique<std::array<Actor*, 4>>();
	for (short i = 0;i < 4;i++)
	{
		(*m_button)[i] = new Actor(p_sceneManager->GetGame());
		Transform* tr = new Transform((*m_button)[i]);
		tr->SetPosition(VGet((Screen::Width / 5) * (i + 1), (Screen::Height / 3) * 2, 0.0f));
		UIRenderer* ui = new UIRenderer((*m_button)[i]);
		ui->SetGrphHandle(m_buttonHandle[i]);
	}

	// タイトルロゴ
	Actor* title = new Actor(p_sceneManager->GetGame());
	Transform* titleTr = new Transform(title);
	titleTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 3, 0.0f));
	titleTr->SetScale(VGet(1.5f, 1.5f, 0.0f));
	UIRenderer* titleUI = new UIRenderer(title);
	titleUI->SetGrphHandle(titleHandle);

	// ボタンマネージャー
	m_buttonManager = std::make_unique<Actor>(p_sceneManager->GetGame());
	new MenuButtonManager(m_buttonManager.get(), this);
	new Input(m_buttonManager.get());
	new Sound(m_buttonManager.get());
}

void MenuScene::Execute()
{
	// 選択中のボタンのサイズ変更
	MenuButtonManager* bmComp = m_buttonManager->GetComponent<MenuButtonManager>();
	for (short i = 0;i < 4;i++)
	{
		Transform* tr = (*m_button)[i]->GetComponent<Transform>();
		tr->SetScale(VGet(1.5f, 1.5f, 0.0f));
		if (i == bmComp->m_currentButton)
		{
			tr->SetScale(VGet(2.0f, 2.0f, 0.0f));
		}
	}
}

SceneType MenuScene::Terminate()
{
	MenuButtonManager* bmComp = m_buttonManager->GetComponent<MenuButtonManager>();
	short playerNum = bmComp->GetPlayerNum();
	p_gameManager->SetPlayerNum(playerNum);

	if (bmComp->m_ok)
	{
		return SceneType::FighterPickScene;
	}
	else
	{
		return SceneType::TitleScene;
	}
}