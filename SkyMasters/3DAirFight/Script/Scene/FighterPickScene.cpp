#include"FighterPickScene.h"
#include"SceneManager.h"
#include"../Screen/Screen.h"
#include"../Game/Game.h"
#include"../Component/Input.h"
#include"../Component/Camera.h"
#include"../Component/BackgroundRenderer.h"
#include"../Component/Transform.h"
#include"../Component/Sound.h"
#include"../Component/Canvas/Canvas.h"
#include"../Component/Canvas/Image.h"
#include"../Behavior/ButtonManager/FighterPickButtonManager.h"
#include"../Loader/FighterDataLoader.h"
#include"../Loader/FighterPartsID.h"

#include<string>

// ロードの準備
bool FighterPickScene::PrepareLoadData()
{
    m_loader.LoadBody();
    m_loader.LoadWing();
    m_loader.LoadDiffuser();
    m_loader.LoadSpecialWeapon();

    short dataNum = m_loader.GetDataNum();
    m_bodyHandles.resize(dataNum);
    m_wingHandles.resize(dataNum);
    m_diffuserHandles.resize(dataNum);

    return true;
}

// 読み込み
bool FighterPickScene::Load()
{
    if (!PrepareLoadData()) { return false; }

    short dataNum = m_loader.GetDataNum();

    // 機体のモデルの画像を配列に
    for (int i = 0; i < dataNum; i++)
    {
        std::string bodyHandle = "../Sprites/Body/BodyParts" + std::to_string(i) + ".png";
        m_bodyHandles[i] = LoadGraph(bodyHandle.c_str());
    }

    // 翼のモデルの画像を配列に
    for (int i = 0; i < dataNum; i++)
    {
        std::string wingHandle = "../Sprites/Wing/WingParts" + std::to_string(i) + ".png";
        m_wingHandles[i] = LoadGraph(wingHandle.c_str());
    }

    // ディフューザーのの画像モデルを配列に
    for (int i = 0; i < dataNum; i++)
    {
        std::string diffHandle = "../Sprites/Diffuser/DiffuserParts" + std::to_string(i) + ".png";
        m_diffuserHandles[i] = LoadGraph(diffHandle.c_str());
    }

    pickUI = LoadGraph("../Sprites/FighterPick_UI.png");
    backgroundHandle = LoadGraph("../Sprites/FighterPick_Background.png");


	return true;
}

// 初期化
void FighterPickScene::Initialize()
{
    Actor* can = new Actor(p_sceneManager->GetGame());
    Canvas* canvas = new Canvas(can, 0, 0, Screen::Width, Screen::Height);

    const unsigned int dataNum = m_loader.GetDataNum();
    std::vector<Actor*>bodyObject{ dataNum };
    std::vector<Actor*>wingObject{ dataNum };
    std::vector<Actor*>diffuserObject{ dataNum };

    // 機体のActorとCompの生成・ハンドルの設定
    for (short i = 0; i < dataNum; i++)
    {
        bodyObject[i] = new Actor(p_sceneManager->GetGame());
        
        new Image(bodyObject[i],canvas);
        //UIRenderer* bodyUI = new UIRenderer(bodyObject[i]);
        //bodyUI->SetGrphHandle(m_bodyHandles[i]);
        Transform* bodyTr = new Transform(bodyObject[i]);
        bodyTr->SetPosition(VGet(Screen::Width / 4, Screen::Height / 2, 0.0f));
    }

    // 翼のActorとCompの生成・ハンドルの設定
    for (short i = 0; i < dataNum; i++)
    {
        wingObject[i] = new Actor(p_sceneManager->GetGame());
        
        new Image(wingObject[i],canvas);
        //UIRenderer* wingUI = new UIRenderer(wingObject[i]);
        //wingUI->SetGrphHandle(m_wingHandles[i]);
        Transform* wingTr = new Transform(wingObject[i]);
        wingTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 2, 0.0f));
    }

    // ディフューザーのActorとCompの生成・ハンドルの設定
    for (short i = 0; i < dataNum; i++)
    {
        diffuserObject[i] = new Actor(p_sceneManager->GetGame());
        
        new Image(diffuserObject[i],canvas);
        //UIRenderer* diffUI = new UIRenderer(diffuserObject[i]);
        //diffUI->SetGrphHandle(m_diffuserHandles[i]);
        Transform* diffTr = new Transform(diffuserObject[i]);
        diffTr->SetPosition(VGet((Screen::Width / 4) * 3, Screen::Height / 2, 0.0f));
    }

    // 芥一の生成
    m_buttonManagerObject = std::make_unique<Actor>(p_sceneManager->GetGame());

    // カメラ 
    Actor* camera = new Actor(p_sceneManager->GetGame());
    new Camera(camera);

    // ボタンマネージャー
    new Input(m_buttonManagerObject.get());
    new FighterPickButtonManager(m_buttonManagerObject.get(),m_bodyHandles, m_wingHandles, m_diffuserHandles,bodyObject, wingObject, diffuserObject,m_loader, this);
    Image* UIComp = new Image(m_buttonManagerObject.get(),canvas);
    UIComp->SetGrphHandle(pickUI);
    Transform* buttonTr = new Transform(m_buttonManagerObject.get());
    buttonTr->SetPosition(VGet(Screen::Width / 4, Screen::Height / 2, 0.0f));
    buttonTr->SetScale(VGet(0.5f, 0.5f, 0.0f));
    new Sound(m_buttonManagerObject.get());
    
    // 背景
    Actor* back = new Actor(p_sceneManager->GetGame());
    BackgroundRenderer* backComp = new BackgroundRenderer(back);
    backComp->SetGrphHandle(backgroundHandle);

    // BGM
    Actor* bgm = new Actor(p_sceneManager->GetGame());
    Sound* bgmComp = new Sound(bgm);
    bgmComp->PlayBGM(BGM::FighterPick);

}

// 更新
void FighterPickScene::Execute()
{

}

// 終了
SceneType FighterPickScene::Terminate()
{
    FighterPartsID id;

    // 選んだIDをゲームマネージャーに渡す
    FighterPickButtonManager* fpbm = m_buttonManagerObject->GetComponent<FighterPickButtonManager>();
    id.bodyID = fpbm->GetBodyID();
    id.wingID = fpbm->GetWingID();
    id.diffuserID = fpbm->GetDiffuserID();

    p_gameManager->SetFighterPartsID(id);

    return SceneType::GameScene;
}