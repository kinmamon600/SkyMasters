#include"DxLib.h"
#include"MenuScene.h"
#include"SceneManager.h"
#include"../Game/GameManager.h"
#include"../Screen/Screen.h"
#include"../Component/SpriteRenderer.h"
#include"../Component/Transform.h"
#include"../Component/Sound.h"
#include"../Component/BackgroundRenderer.h"
#include"../Component/Input.h"
#include"../Component/Camera.h"
#include"../Behavior/ButtonManager/MenuButtonManager.h"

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
	// カメラ
	Actor* camera = new Actor(p_sceneManager->GetGame());
	Camera* cameraComp = new Camera(camera);

	// ボタン
	std::array<Actor*, 4> button;
	for (short i = 0;i < 4;i++)
	{
		button[i] = new Actor(p_sceneManager->GetGame());
		Transform* tr = new Transform(button[i]);
		tr->SetPosition(VGet((Screen::Width / 5) * (i + 1), (Screen::Height / 3) * 2, 0.0f));
		SpriteRenderer* ui = new SpriteRenderer(button[i]);
		ui->SetGrphHandle(m_buttonHandle[i]);
	}

	// ボタンマネージャー
	m_buttonManager = std::make_unique<Actor>(p_sceneManager->GetGame());
	new MenuButtonManager(m_buttonManager.get(), this, button);
	new Input(m_buttonManager.get());
	new Sound(m_buttonManager.get());

	// タイトルロゴ
	Actor* title = new Actor(p_sceneManager->GetGame());
	Transform* titleTr = new Transform(title);
	titleTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 3, 0.0f));
	titleTr->SetScale(VGet(1.5f, 1.5f, 0.0f));
	SpriteRenderer* titleUI = new SpriteRenderer(title);
	titleUI->SetGrphHandle(titleHandle);

	// 背景
	Actor* back = new Actor(p_sceneManager->GetGame());
	BackgroundRenderer* backComp = new BackgroundRenderer(back);
	backComp->SetGrphHandle(backgroundHandle);

}

void MenuScene::Execute()
{
	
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