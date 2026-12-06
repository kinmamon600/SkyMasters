#ifndef _TURN_H
#define _TURN_H

// ライブラリ・ヘッダ
#include "FighterController.h"

/// <summary>
/// 自機のオートターン制御クラス
/// </summary>
class Turn : public FighterController
{
public:
	// コンストラクタ
	Turn(FighterMotor* motor) : FighterController(motor) {}

	// デストラクタ
	~Turn() {}

private:

};

#endif