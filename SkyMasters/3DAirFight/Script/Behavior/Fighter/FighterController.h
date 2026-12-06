#ifndef _FIGHTERCONTROLLER_H
#define _FIGHTERCONTROLLER_H

// 前方宣言
class Actor;

/// <summary>
/// 自機の制御基底クラス
/// </summary>
class FighterController
{
public:
	// コンストラクタ
	FighterController(){}

	// デストラクタ
	virtual ~FighterController(){}

	// 処理の開始
	virtual void Enter(Actor* p_fighter, Actor* p_camera) = 0;

	// 更新
	virtual void Update(Actor* p_fighter, Actor* p_camera) = 0;

	// 処理の終了
	virtual void Exit(Actor* p_fighter, Actor* p_camera) = 0;
};

#endif