#include<string>

#include "FighterPickScene.h"
#include "SceneManager.h"
#include "Screen/Screen.h"
#include "Game/GameManager.h"
#include "Actor/Actor.h"
#include "Loader/FighterDataLoader.h"
#include "Loader/FighterPartsID.h"
#include "Component/Input.h"
#include "Component/Camera.h"
#include "Component/BackgroundRenderer.h"
#include "Component/Transform.h"
#include "Component/Sound.h"
#include "Component/Canvas/Canvas.h"
#include "Component/Canvas/Image.h"
#include "Behavior/ButtonManager/FighterPickButtonManager.h"
#include "Behavior/ShowFighter.h"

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
    m_operatingInstructionsHandle = LoadGraph("../Sprites/UI_OperatingInstructions_FighterPick.png");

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

    // プレイヤーの数だけ表示設定
    for (unsigned short i = 0; i < p_gameManager->GetPlayerNum(); ++i)
    {
        // 機体モデルの座標設定
        VECTOR model_pos = VGet(100.0f * (float)i, 0.0f, 0.0f);

        // 芥一の生成
        m_buttonManagerObject[i] = std::make_unique<Actor>(p_sceneManager->GetGame());

        // カメラ
        Actor* cameraAct = new Actor(p_sceneManager->GetGame());
        Camera* camera = new Camera(cameraAct);
        camera->SetPosition(VGet(100.0f * (float)i, 10.0f, 18.0f));
        camera->SetTarget(model_pos);

        // 自身が使用する画面範囲の設定
        float cam_minX = 0.0f;
        float cam_maxX = 0.0f;
        float cam_minY = 0.0f;
        float cam_maxY = 0.0f;
        float cam_centerX = 0.0f;
        float cam_centerY = 0.0f;

        switch (p_gameManager->GetPlayerNum())
        {
        case 1:
            cam_minX = 0.0f;
            cam_maxX = Screen::Width;

            cam_minY = 0.0f;
            cam_maxY = Screen::Height;

            cam_centerX = Screen::Width / 2;
            cam_centerY = Screen::Height / 2;
            break;
        case 2:
            cam_minX = i * Screen::Width / 2;
            cam_maxX = cam_minX + Screen::Width / 2;

            cam_minY = 0.0f;
            cam_maxY = Screen::Height;

            cam_centerX = cam_minX + Screen::Width / 4;
            cam_centerY = Screen::Height / 2;
            break;
        case 3:
        case 4:
            cam_minX = (i % 2) * Screen::Width / 2;
            cam_maxX = cam_minX + Screen::Width / 2;

            cam_minY = (i / 2) * Screen::Height / 2;
            cam_maxY = cam_minY + Screen::Height / 2;

            cam_centerX = cam_minX + Screen::Width / 4;
            cam_centerY = cam_minY + Screen::Height / 4;
            break;
        default:
            break;
        }

        camera->SetDispArea(cam_minX, cam_minY, cam_maxX, cam_maxY);
        camera->SetDispCenter(cam_centerX, cam_centerY);

        // 画像生成位置の設定
        float partsOffsetX = (cam_centerX - cam_minX) / 2;
        float partsPosY = cam_centerY - (cam_centerY - cam_minY) / 2;

        // 機体のActorとCompの生成・ハンドルの設定
        for (unsigned short j = 0; j < dataNum; j++)
        {
            bodyObject[j] = new Actor(p_sceneManager->GetGame());

            new Image(bodyObject[j], canvas);
            Transform* bodyTr = new Transform(bodyObject[j]);
            bodyTr->SetPosition(VGet(cam_centerX - partsOffsetX, partsPosY, 0.0f));
        }

        // 翼のActorとCompの生成・ハンドルの設定
        for (unsigned short j = 0; j < dataNum; j++)
        {
            wingObject[j] = new Actor(p_sceneManager->GetGame());

            new Image(wingObject[j], canvas);
            Transform* wingTr = new Transform(wingObject[j]);
            wingTr->SetPosition(VGet(cam_centerX, partsPosY, 0.0f));
        }

        // ディフューザーのActorとCompの生成・ハンドルの設定
        for (unsigned short j = 0; j < dataNum; j++)
        {
            diffuserObject[j] = new Actor(p_sceneManager->GetGame());

            new Image(diffuserObject[j], canvas);
            Transform* diffTr = new Transform(diffuserObject[j]);
            diffTr->SetPosition(VGet(cam_centerX + partsOffsetX, partsPosY, 0.0f));
        }

        // ボタンマネージャー
        Input* inComp = new Input(m_buttonManagerObject[i].get());
        inComp->SetPlayerNum(static_cast<Input::PlayerNum>(i));
        FighterPickButtonManager* buttonManager = new FighterPickButtonManager(m_buttonManagerObject[i].get(), m_bodyImgHandles, m_wingImgHandles, m_diffuserImgHandles, bodyObject, wingObject, diffuserObject, m_loader, this);
        buttonManager->SetPartsPositions(cam_centerX - partsOffsetX, cam_centerX, cam_centerX + partsOffsetX, partsPosY);
        Image* UIComp = new Image(m_buttonManagerObject[i].get(), canvas);
        UIComp->SetGrphHandle(pickUI);
        Transform* buttonTr = new Transform(m_buttonManagerObject[i].get());
        buttonTr->SetPosition(VGet(cam_centerX - partsOffsetX, partsPosY, 0.0f));
        buttonTr->SetScale(VGet(0.5f, 0.5f, 0.0f));
        new Sound(m_buttonManagerObject[i].get());

        // 機体表示
        Actor* showFighter = new Actor(p_sceneManager->GetGame());
        new ShowFighter(showFighter, buttonManager, &m_loader,
            &m_bodyModelHandles, &m_wingModelHandles, &m_diffuserModelHandles,
            m_difTxMask, m_canopyTxMask, m_emiTxMask);
        Transform* showFighterTr = showFighter->GetComponent<Transform>();
        showFighterTr->SetPosition(model_pos);
    }

    // 背景
    Actor* back = new Actor(p_sceneManager->GetGame());
    BackgroundRenderer* backComp = new BackgroundRenderer(back);
    backComp->SetGrphHandle(backgroundHandle);

    // BGM
    Actor* bgm = new Actor(p_sceneManager->GetGame());
    Sound* bgmComp = new Sound(bgm);
    bgmComp->PlayBGM(BGM::FighterPick);

    // 操作方法
    Actor* operatingInstructions = new Actor(p_sceneManager->GetGame());
    Image* operatingInstructionsImg = new Image(operatingInstructions, canvas);
    operatingInstructionsImg->SetGrphHandle(m_operatingInstructionsHandle);
    Transform* operatingInstructionsTr = new Transform(operatingInstructions);

    if (p_gameManager->GetPlayerNum() < 3)
    {
        operatingInstructionsTr->SetPosition(VGet(Screen::Width / 2, Screen::Height + m_operatingInstructionsOffsetY, 0.0f));
    }
    else
    {
        operatingInstructionsTr->SetPosition(VGet(Screen::Width / 2, Screen::Height / 2, 0.0f));
    }
}

// 更新
void FighterPickScene::Execute()
{

}

// 終了
SceneType FighterPickScene::Terminate()
{
    // 選んだIDをゲームマネージャーに渡す
    for (unsigned short i = 0; i < p_gameManager->GetPlayerNum(); ++i)
    {
        FighterPartsID id;
        FighterPickButtonManager* fpbm = m_buttonManagerObject[i]->GetComponent<FighterPickButtonManager>();
        id.bodyID = fpbm->GetBodyID();
        id.wingID = fpbm->GetWingID();
        id.diffuserID = fpbm->GetDiffuserID();

        p_gameManager->SetFighterPartsID(i, id);
    }
    switch (p_gameManager->GetPlayMode())
    {
    case PlayMode::Game:
        return SceneType::GameScene;
        break;

    case PlayMode::Boss:
        return SceneType::BossScene;
        break;

    default:
        break;
    }
}