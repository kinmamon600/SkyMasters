#pragma once

class StateManager;

enum class StateType
{
	Move,	  // 移動
	Warp,	  // ワープ
	Stan,	  // スタン
	StanWarp, // 初期値にワープ
	Dead,	  // 死亡
};

/// <summary>
/// 全ステート共通の基底クラス
/// </summary>
class StateBase
{
public:
	StateBase(StateManager* state) { p_stateManager = state; }

	virtual ~StateBase(){}

	// 初期化
	virtual void Initialize() = 0;

	// 更新
	virtual void Execute() = 0;

	// 終了
	virtual void Terminate() = 0;
protected:
	// ステート管理クラス
	StateManager* p_stateManager;
};