// ライブラリ・ヘッダ
#include "PlayerIconController.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"
#include "Component/SpriteRenderer.h"
#include "Component/Camera.h"

// 更新
void PlayerIconController::Update()
{
	// 非表示設定なら更新しない
	if (!m_isDisp) { return; }

	// カメラの取得
	Camera* cam = m_owner->GetComponent<Camera>();

	// アイコンの表示位置を更新
	for (unsigned int i = 0; i < p_otherPlayerActors.size(); ++i)
	{
		// アイコンのレンダラー取得
		SpriteRenderer* sr = p_icons.at(i)->GetComponent<SpriteRenderer>();

		// 他プレイヤーの画面上座標取得
		Transform* p_tr = p_otherPlayerActors.at(i)->GetComponent<Transform>();
		VECTOR disp_pos = cam->ConvPos2Disp(p_tr->GetPosition(), m_areaMinX, m_areaMinY, m_areaMaxX, m_areaMaxY);
		//VECTOR disp_pos = cam->ConvPos2Disp(p_tr->GetPosition(), 0, 0, 0, 0);
		//VECTOR disp_pos = cam->ConvPos2Disp(p_tr->GetPosition());

		// 範囲内外の判定
		if (disp_pos.z < 0.0f || disp_pos.z > 1.0f)
		{
			// 範囲外の時表示にして処理終了
			sr->SetIsVisible(false);
			continue;
		}
		sr->SetIsVisible(true);

		// アイコン座標の更新
		Transform* i_tr = p_icons.at(i)->GetComponent<Transform>();
		disp_pos.y += m_iconOffsetY;
		disp_pos.z = 0.0f;
		i_tr->SetPosition(disp_pos);
	}
}

// 他プレイヤーの追加
void PlayerIconController::AddOtherPlayer(Actor* actor, int img_handle)
{
	// 他プレイヤーのアクター登録
	p_otherPlayerActors.push_back(actor);

	// 対応したアイコンの生成
	Actor* icon = new Actor(m_owner->GetGame());
	Transform* tr = new Transform(icon);
	SpriteRenderer* sr = new SpriteRenderer(icon);
	sr->SetGrphHandle(img_handle);
	p_icons.push_back(icon);
}

// 全アイコンの表示設定
void PlayerIconController::SetDisp(bool disp)
{
	m_isDisp = disp;

	if (m_isDisp) { return; }

	// 非表示設定
	for (auto icon : p_icons)
	{
		SpriteRenderer* sr = icon->GetComponent<SpriteRenderer>();
		sr->SetIsVisible(false);
	}
}
