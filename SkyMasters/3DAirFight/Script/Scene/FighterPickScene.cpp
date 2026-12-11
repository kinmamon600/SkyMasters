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
#include "Behavior/ShowFighter.h"
#include "Behavior/TestMover.h"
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
    m_bodyImgHandles.resize(dataNum);
    m_wingImgHandles.resize(dataNum);
    m_diffuserImgHandles.resize(dataNum);
    m_bodyModelHandles.resize(dataNum);
    m_wingModelHandles.resize(dataNum);
    m_diffuserModelHandles.resize(dataNum);

    return true;
}

// 読み込み
bool FighterPickScene::Load()
{
    if (!PrepareLoadData()) { return false; }

    short dataNum = m_loader.GetDataNum();

    // 機体の画像とモデルを配列に
    for (int i = 0; i < dataNum; i++)
    {
        std::string bodyImgPath = "../Sprites/Body/BodyParts" + std::to_string(i) + ".png";
        m_bodyImgHandles[i] = LoadGraph(bodyImgPath.c_str());

        std::string bodyModelPath = "../3DModel/BodyParts" + std::to_string(i) + ".mv1";
        m_bodyModelHandles[i] = MV1LoadModel(bodyModelPath.c_str());
    }

    // 翼の画像とモデルを配列に
    for (int i = 0; i < dataNum; i++)
    {
        std::string wingImgPath = "../Sprites/Wing/WingParts" + std::to_string(i) + ".png";
        m_wingImgHandles[i] = LoadGraph(wingImgPath.c_str());

        std::string wingModelPath = "../3DModel/WingParts" + std::to_string(i) + ".mv1";
        m_wingModelHandles[i] = MV1LoadModel(wingModelPath.c_str());
    }

    // ディフューザーの画像とモデルを配列に
    for (int i = 0; i < dataNum; i++)
    {
        std::string diffImgPath = "../Sprites/Diffuser/DiffuserParts" + std::to_string(i) + ".png";
        m_diffuserImgHandles[i] = LoadGraph(diffImgPath.c_str());

        std::string diffModelPath = "../3DModel/DiffuserParts" + std::to_string(i) + ".mv1";
        m_diffuserModelHandles[i] = MV1LoadModel(diffModelPath.c_str());
    }

    pickUI = LoadGraph("../Sprites/FighterPick_UI.png");
    backgroundHandle = LoadGraph("../Sprites/FighterPick_Background.png");

    // 機体のテクスチャマスク設定
    int dif_tx = LoadGraph("../Texture/FighterTextureCo.png");
    int canopy_tx = LoadGraph("../Texture/FighterTextureCanopy.png");
    int emi_tx = LoadGraph("../Texture/FighterTextureEm.png");
    m_difTxMask = { dif_tx,
        GetColorF(0.4f, 0.4f, 0.4f, 1.0f),
        GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
        GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
        GetColorF(0.8f, 0.8f, 0.8f, 1.0f),
        64.0f };
    m_canopyTxMask = { canopy_tx,
        GetColorF(0.588f, 0.588f, 0.588f, 1.0f),
        GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
        GetColorF(0.1f, 0.1f, 0.1f, 1.0f),
        GetColorF(0.275f, 0.314f, 0.431f, 1.0f),
        100.0f };
    m_emiTxMask = { emi_tx,
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        GetColorF(1.0f, 1.0f, 1.0f, 1.0f),
        GetColorF(0.0f, 0.0f, 0.0f, 1.0f),
        0.0f };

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
        bodyTr->SetPosition(VGet(Screen::Width / 4, Screen::Height / 4, 0.0f));
    }

    // 翼のActorとCompの生成・ハンドルの設定
    for (short i = 0; i < dataNum; i++)
    {
        wingObject[i] = new Actor(p_sceneManager->GetGame());
        
        new Image(wingObject[i],canvas);
        //UIRenderer* wingUI = new UIRenderer(wingObject[i]);
        //wingUI->SetGrphHandle(m_wingHandles[i]);
        Transform* wingTr = new Transform(wingObject[i]);
        wingTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 4, 0.0f));
    }

    // ディフューザーのActorとCompの生成・ハンドルの設定
    for (short i = 0; i < dataNum; i++)
    {
        diffuserObject[i] = new Actor(p_sceneManager->GetGame());
        
        new Image(diffuserObject[i],canvas);
        //UIRenderer* diffUI = new UIRenderer(diffuserObject[i]);
        //diffUI->SetGrphHandle(m_diffuserHandles[i]);
        Transform* diffTr = new Transform(diffuserObject[i]);
        diffTr->SetPosition(VGet((Screen::Width / 4) * 3, Screen::Height / 4, 0.0f));
    }

    // 芥一の生成
    m_buttonManagerObject = std::make_unique<Actor>(p_sceneManager->GetGame());

    // カメラ 
    Actor* cameraAct = new Actor(p_sceneManager->GetGame());
    Camera* camera = new Camera(cameraAct);
    new Input(cameraAct);
    TestMover* mover = new TestMover(cameraAct, 10.0f);

    // ボタンマネージャー
    new Input(m_buttonManagerObject.get());
    FighterPickButtonManager* buttonManager = new FighterPickButtonManager(m_buttonManagerObject.get(),m_bodyImgHandles, m_wingImgHandles, m_diffuserImgHandles,bodyObject, wingObject, diffuserObject,m_loader, this);
    Image* UIComp = new Image(m_buttonManagerObject.get(),canvas);
    UIComp->SetGrphHandle(pickUI);
    Transform* buttonTr = new Transform(m_buttonManagerObject.get());
    buttonTr->SetPosition(VGet(Screen::Width / 4, Screen::Height / 4, 0.0f));
    buttonTr->SetScale(VGet(0.5f, 0.5f, 0.0f));
    new Sound(m_buttonManagerObject.get());
    
    // 機体表示
    Actor* showFighter = new Actor(p_sceneManager->GetGame());
    new ShowFighter(showFighter, buttonManager, &m_loader,
        &m_bodyModelHandles, &m_wingModelHandles, &m_diffuserModelHandles,
        m_difTxMask, m_canopyTxMask, m_emiTxMask);
    Transform* showFighterTr = new Transform(showFighter);
    //camera->SetTarget(VGet(0.0f, -100.0f, 0.0f));
    //ModelRenderer* test_mr = new ModelRenderer(showFighter);
    //test_mr->SetModelHandle(m_bodyModelHandles.at(0));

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