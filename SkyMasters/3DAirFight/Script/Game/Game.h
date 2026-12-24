#ifndef _GAME_H
#define _GAME_H

#include <vector>
#include <algorithm>

// ライブラリ・ヘッダ
//#include "../Input/InputManager.h"

// 前方宣言
class Actor;
class Component;
class SceneManager;
class InputManager;
class ComponentManager;
class GameManager;
class SoundManager;
class ObserverManager;
class ResourceManager;

/// <summary>
/// ゲームそのもの
/// </summary>
class Game
{
public:
    Game(){}
    ~Game();

    // ゲームの初期化
    void Initialize();

    // ゲームの更新
    bool Update();

    // ゲームの終了
    // アクターやコンポーネントのメモリを解放する
    void Terminate();

    // 新規アクターの追加
    void AddActor(Actor* p_actor);

    // アクターの削除
    void RemoveActor(Actor* p_actor);

    // コンポーネントの追加
    void AddComponent(Component* p_component);

    // コンポーネントの削除
    void RemoveComponent(Component* p_component);

    // 全アクターの削除
    void RemoveActorAll();

    // 入力管理クラスの取得
    InputManager* GetInputManager() const;

    // コンポーネント管理クラスの取得
    ComponentManager* GetComponentManager() const;

    // サウンド管理クラスの取得
    SoundManager* GetSoundManager() const;

    // 通知管理クラスの取得
    ObserverManager* GetObserverManager() const;

    // ゲーム管理クラスの取得
    GameManager* GetGameManager() const;

    // リソース管理クラスの取得
    ResourceManager* GetResourceManager() const;

    // 全アクターの配列の参照取得
    std::vector<Actor*>& GetAllActors();

private:
    // シーン管理クラス
    SceneManager* p_sceneManager = nullptr;

    // 入力管理クラス
    InputManager* p_inputManager = nullptr;

    // コンポーネント管理クラス
    ComponentManager* p_componentManager = nullptr;

    // サウンド管理クラス
    SoundManager* p_soundManager = nullptr;

    // 通知管理クラス
    ObserverManager* p_observerManager = nullptr;

    // ゲーム管理クラス
    GameManager* p_gameManager = nullptr;

    // リソース管理クラス
    ResourceManager* p_resourceManager = nullptr;

    // 存在するActorの動的配列
    std::vector<Actor*> p_actors;

    // 保留中のActorの動的配列
    std::vector<Actor*> p_pendingActors;

    // Actorを追加しようとしているか
    bool m_updatingActors = true;

    // 入力の更新
    // 以降の処理の実行可否を返す
    bool UpdateInput();
};

#endif
