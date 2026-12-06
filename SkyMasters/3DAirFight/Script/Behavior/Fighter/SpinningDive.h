#ifndef _SPINNINGDIVE_H
#define _SPINNINGDIVE_H

// ライブラリ・ヘッダ
#include "FighterController.h"

/// <summary>
/// 自機のきりもみ制御クラス
/// </summary>
class SpinningDive : public FighterController
{
public:
	// コンストラクタ
	SpinningDive(FighterMotor* motor) : FighterController(motor) {}

	// デストラクタ
	~SpinningDive() {}

private:

};

#endif