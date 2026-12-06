#ifndef _FIGHTERCONTROLLER_H
#define _FIGHTERCONTROLLER_H

// 前方宣言
class FighterMotor;

/// <summary>
/// 自機の制御基底クラス
/// </summary>
class FighterController
{
public:
	// コンストラクタ
	FighterController(FighterMotor* motor) : p_motor(motor) {}

	// デストラクタ
	virtual ~FighterController(){}

protected:
	// 自機の制御クラス
	FighterMotor* p_motor;
};

#endif