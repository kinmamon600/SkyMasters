#include"TitleScene.h"
#include"SceneManager.h"
#include"../Screen/Screen.h"
#include"../Game/Game.h"
#include"../Game/SoundManager/SoundLilst.h"
#include"../Behavior/ButtonManager/TitleButtonManager.h"
#include"../Component/Input.h"
#include"../Component/Camera.h"
#include"../Component/SpriteRenderer.h"
#include"../Component/Transform.h"
#include"../Component/BackgroundRenderer.h"
#include"../Component/Sound.h"


// 読み込み
bool TitleScene::Load()
{
	startHandle = LoadGraph("../Sprites/Button_START.png");
	endHandle = LoadGraph("../Sprites/Button_END.png");
	backgroundHandle = LoadGraph("../Sprites/Title_Background.png");
	titleHandle = LoadGraph("../Sprites/Title.png");

	return true;
}

// 初期化
void TitleScene::Initialize()
{
	// 芥一の生成
	m_buttonManagerObject = std::make_unique<Actor>(p_sceneManager->GetGame());	// ボタンマネージャー

	// カメラ
	Actor* camera = new Actor(p_sceneManager->GetGame());
	new Camera(camera);

	// スタートボタン
	Actor* start = new Actor(p_sceneManager->GetGame());
	SpriteRenderer* startSprite = new SpriteRenderer(start);
	startSprite->SetGrphHandle(startHandle);
	Transform* startTr = new Transform(start);
	startTr->SetPosition(VGet(Screen::Width / 3, Screen::Height / 3 * 2, 0.0f));

	// エンドボタン
	Actor* end = new Actor(p_sceneManager->GetGame());
	SpriteRenderer* endSprite = new SpriteRenderer(end);
	endSprite->SetGrphHandle(endHandle);
	Transform* endTr = new Transform(end);
	endTr->SetPosition(VGet(Screen::Width / 3 * 2, Screen::Height / 3 * 2, 0.0f));

	// ボタンマネージャー
	new TitleButtonManager(m_buttonManagerObject.get(), this, start, end);
	new Input(m_buttonManagerObject.get());
	new Sound(m_buttonManagerObject.get());

	// 背景
	Actor* back = new Actor(p_sceneManager->GetGame());
	BackgroundRenderer* backComp = new BackgroundRenderer(back);
	backComp->SetGrphHandle(backgroundHandle);

	// タイトルロゴ
	Actor* title = new Actor(p_sceneManager->GetGame());
	SpriteRenderer* titleUI = new SpriteRenderer(title);
	titleUI->SetGrphHandle(titleHandle);
	Transform* titleTr = new Transform(title);
	titleTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 3 * 1, 0.0f));
	titleTr->SetScale(VGet(1.5f, 1.5f, 0.0f));

	// BGM
	Actor* bgm = new Actor(p_sceneManager->GetGame());
	Sound* bgmComp = new Sound(bgm);
	bgmComp->PlayBGM(BGM::Title);
}

// 更新
void TitleScene::Execute()
{
	
}

// 終了
SceneType TitleScene::Terminate()
{
	TitleButtonManager* buttonComp = m_buttonManagerObject->GetComponent<TitleButtonManager>();

	switch (buttonComp->m_currentButton)
	{
	case TitleButtonManager::TitleButtonType::Start:
		return SceneType::MenuScene;
		break;
	case TitleButtonManager::TitleButtonType::End:
		return SceneType::Exit;
		break;
	default:
		break;
	}
}