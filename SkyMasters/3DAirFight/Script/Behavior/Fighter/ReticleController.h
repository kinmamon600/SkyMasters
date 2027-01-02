#ifndef _RETICLECONTROLLER_H
#define _RETICLECONTROLLER_H

// ライブラリ・ヘッダ
#include "Behavior/MonoBehavior.h"

/// <summary>
/// レティクル制御クラス
/// レティクル1つ1つにアタッチするのではなく、自機にアタッチし複数のレティクルを制御する
/// </summary>
class ReticleController : public MonoBehavior
{
public:
	// コンストラクタ
	ReticleController(Actor* owner, Actor* reticle1, Actor* reticle2, Actor* cam_act);

	// デストラクタ
	// レティクルの消去も行う
	~ReticleController();

	// レティクルの表示
	void DispReticle();

	// レティクルの非表示
	void HiddenReticle();

	// レティクルの画面上表示位置の取得
	VECTOR GetReticleDispPosition(unsigned short num);

private:
	// レティクルのアクター
	Actor* p_myReticles[2];

	// カメラのアクター
	Actor* p_myCameraActor;

	// レティクルと自機の距離
	const float m_reticleDistance[2] = {50.0f, 90.0f};
};

#endif