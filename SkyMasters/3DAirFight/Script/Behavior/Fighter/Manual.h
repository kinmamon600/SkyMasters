#ifndef _MANUAL_H
#define _MANUAL_H

// ライブラリ・ヘッダ
#include "FighterController.h"

/// <summary>
/// 自機のマニュアル操作クラス
/// </summary>
class Manual : public FighterController
{
public:
	// コンストラクタ
	Manual(FighterMotor* motor) : FighterController(motor) {}

	// デストラクタ
	~Manual(){}

private:

};

#endif