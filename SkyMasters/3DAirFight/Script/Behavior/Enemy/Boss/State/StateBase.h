#pragma once

class StateManager;

enum class StateType
{
	Move,
	Warp,
	Stan,
	Dead,
};

/// <summary>
/// 全ステート共通の基底クラス
/// </summary>
class StateBase
{
public:
	StateBase(){}

	virtual ~StateBase(){}

	// 初期化
	virtual void Initialize() = 0;

	// 更新
	virtual void Execute() = 0;

	// 終了
	virtual StateType Terminate() = 0;

protected:
};