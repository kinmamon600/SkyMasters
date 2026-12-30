#include"TitleScene.h"
#include"SceneManager.h"
#include"../Screen/Screen.h"
#include"../Game/Game.h"
#include"../Game/SoundManager/SoundLilst.h"
#include"../Behavior/ButtonManager/TitleButtonManager.h"
#include"../Component/Input.h"
#include"../Component/Camera.h"
#include"../Component/Transform.h"
#include"../Component/BackgroundRenderer.h"
#include"../Component/Sound.h"
#include"../Component/Canvas/Canvas.h"
#include"../Component/Canvas/Button.h"
#include"../Component/Canvas/Image.h"


// 読み込み
bool TitleScene::Load()
{
	m_startHandle = LoadGraph("../Sprites/Button_START.png");
	m_bossHandle = LoadGraph("../Sprites/Bom.png");
	m_endHandle = LoadGraph("../Sprites/Button_END.png");
	m_backgroundHandle = LoadGraph("../Sprites/Title_Background.png");
	m_titleHandle = LoadGraph("../Sprites/Title.png");
	m_operatingInstructionsHandle = LoadGraph("../Sprites/UI_OperatingInstructions_Title.png");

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

	// キャンバス
	Actor* can = new Actor(p_sceneManager->GetGame());
	Canvas* canvas = new Canvas(can, 0, 0, Screen::Width, Screen::Height);

	// スタートボタン
	Actor* start = new Actor(p_sceneManager->GetGame());
	new Input(start);
	Button* startButton = new Button(start, canvas);
	startButton->SetGrphHandle(m_startHandle);
	Transform* startTr = new Transform(start);
	startTr->SetPosition(VGet(Screen::Width / 4, Screen::Height / 3 * 2, 0.0f));

	// ボスボタン
	Actor* boss = new Actor(p_sceneManager->GetGame());
	new Input(boss);
	Button* bossButton = new Button(boss, canvas);
	bossButton->SetGrphHandle(m_bossHandle);
	Transform* bossTr = new Transform(boss);
	bossTr->SetPosition(VGet(Screen::Width / 4 * 2, Screen::Height / 3 * 2, 0.0f));

	// エンドボタン
	Actor* end = new Actor(p_sceneManager->GetGame());
	new Input(end);
	Button* endButton = new Button(end,canvas);
	endButton->SetGrphHandle(m_endHandle);
	Transform* endTr = new Transform(end);
	endTr->SetPosition(VGet(Screen::Width / 4 * 3, Screen::Height / 3 * 2, 0.0f));

	// ボタンマネージャー
	new TitleButtonManager(m_buttonManagerObject.get(), this, p_gameManager, start, boss, end);
	new Input(m_buttonManagerObject.get());
	new Sound(m_buttonManagerObject.get());

	// 背景
	Actor* back = new Actor(p_sceneManager->GetGame());
	BackgroundRenderer* backComp = new BackgroundRenderer(back);
	backComp->SetGrphHandle(m_backgroundHandle);

	// タイトルロゴ
	Actor* title = new Actor(p_sceneManager->GetGame());
	Image* titleUI = new Image(title,canvas);
	titleUI->SetGrphHandle(m_titleHandle);
	Transform* titleTr = new Transform(title);
	titleTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 3 * 1, 0.0f));
	titleTr->SetScale(VGet(1.5f, 1.5f, 0.0f));

	// BGM
	Actor* bgm = new Actor(p_sceneManager->GetGame());
	Sound* bgmComp = new Sound(bgm);
	bgmComp->PlayBGM(BGM::Title);

	// 操作方法
	Actor* operatingInstructions = new Actor(p_sceneManager->GetGame());
	Image* operatingInstructionsImg = new Image(operatingInstructions, canvas);
	operatingInstructionsImg->SetGrphHandle(m_operatingInstructionsHandle);
	Transform* operatingInstructionsTr = new Transform(operatingInstructions);
	operatingInstructionsTr->SetPosition(VGet(Screen::Width / 2, Screen::Height + m_operatingInstructionsOffsetY, 0.0f));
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

	case TitleButtonManager::TitleButtonType::Boss:
		return SceneType::MenuScene;
		break;

	case TitleButtonManager::TitleButtonType::End:
		return SceneType::Exit;
		break;

	default:
		break;
	}
}