// ライブラリ・ヘッダ
#include "ShowFighter.h"

#include "World/WorldSettings.h"
#include "Component/Transform.h"
#include "Component/ModelRenderer.h"
#include "Behavior/ButtonManager/FighterPickButtonManager.h"
#include "Behavior/Fighter/FighterParts.h"

// コンストラクタ
ShowFighter::ShowFighter(Actor* owner, FighterPickButtonManager* manager,
	FighterDataLoader* loader,
	std::vector<int>* body_h,
	std::vector<int>* wing_h,
	std::vector<int>* diff_h,
	ModelRenderer::TextureMask dif_tm,
	ModelRenderer::TextureMask canopy_tm,
	ModelRenderer::TextureMask emi_tm)
	: MonoBehavior(owner), p_buttonManager(manager),
	  p_fighterDataLoader(loader),
	  p_bodyModelHandles(body_h),
	  p_wingModelHandles(wing_h),
	  p_diffModelHandles(diff_h),
	  m_difTxMask(dif_tm),
	  m_canopyTxMask(canopy_tm),
	  m_emiTxMask(emi_tm)
{
	// 自身にトランスフォームをアタッチ
	Transform* tr = new Transform(owner);
	tr->SetPosition(VGet(0.0f, -100.0f, 0.0f));

	// 自身にレンダラーをアタッチ
	p_bodyRenderer = new ModelRenderer(owner);
	p_bodyRenderer->SetScale(VGet(1.0f, 1.0f, 1.0f));

	// ボディが変更されたときの処理で初期表示
	ChangeBody();
}

// デストラクタ
//ShowFighter::~ShowFighter()
//{
//	
//}

// 更新
void ShowFighter::Update()
{
	// マネージャから現在のIDを取得
	unsigned short body_id = p_buttonManager->GetBodyID();
	unsigned short wing_id = p_buttonManager->GetWingID();
	unsigned short diff_id = p_buttonManager->GetDiffuserID();

	// 前回とIDが異なっていたら表示するパーツの変更
	if (body_id != m_bodyID)
	{
		m_bodyID = body_id;
		m_wingID = wing_id;
		m_diffID = diff_id;
		ChangeBody();
		return;
	}

	if (wing_id != m_wingID)
	{
		m_wingID = wing_id;
		m_diffID = diff_id;
		ChangeWing();
		return;
	}

	if (diff_id != m_diffID)
	{
		m_diffID = diff_id;
		ChangeDiff();
		return;
	}
}

// ボディを変更
void ShowFighter::ChangeBody()
{
	// ボディのモデルを変更
	p_bodyRenderer->SetModelHandle(p_bodyModelHandles->at(m_bodyID));
	p_bodyRenderer->AddTextureMask(m_difTxMask);
	p_bodyRenderer->AddTextureMask(m_canopyTxMask);
	p_bodyRenderer->AddTextureMask(m_emiTxMask);

	// ウィングが変更されたときの処理でウィングとディフューザーを更新
	ChangeWing();
}

// ウィングを変更
void ShowFighter::ChangeWing()
{
	// ウィング・ディフューザーをクリア
	ClearWings();
	ClearDiffs();

	// パーツの情報を取得
	BodyData body_data = p_fighterDataLoader->GetBody(m_bodyID);
	WingData wing_data = p_fighterDataLoader->GetWing(m_wingID);

	// ボディのトランスフォーム取得
	Transform* body_tr = m_owner->GetComponent<Transform>();

	// ウィングのアクターとモデルを生成
	for (unsigned short i = 0; i < body_data.position.size(); ++i)
	{
		p_wingActors.push_back(new Actor(m_owner->GetGame()));

		new Transform(p_wingActors.at(i));

		// 座標と回転の設定
		VECTOR wing_offset = body_data.position.at(i);
		wing_offset.x /=  WorldSettings::WorldScale;
		wing_offset.y /=  WorldSettings::WorldScale;
		wing_offset.z /= -WorldSettings::WorldScale;
		new FighterParts(p_wingActors.at(i), body_tr, wing_offset, body_data.rotation.at(i));

		// レンダラーとモデル、テクスチャマスクの設定
		ModelRenderer* wing_mr = new ModelRenderer(p_wingActors.at(i));
		wing_mr->SetScale(VGet(1.0f, 1.0f, 1.0f));
		wing_mr->SetModelHandle(p_wingModelHandles->at(m_wingID));
		wing_mr->AddTextureMask(m_difTxMask);
		wing_mr->AddTextureMask(m_canopyTxMask);
		wing_mr->AddTextureMask(m_emiTxMask);

		// ディフューザーのアクターとモデルを生成
		for (unsigned short j = 0; j < wing_data.position.size(); ++j)
		{
			//printfDx("ウィング:%d  ディフューザー:%d\n", i, j);
			Actor* diff_act = new Actor(m_owner->GetGame());
			p_diffActors.push_back(diff_act);

			new Transform(diff_act);

			// 座標と回転の設定
			VECTOR diff_offset = wing_data.position.at(j);
			diff_offset.x /=  WorldSettings::WorldScale;
			diff_offset.y /=  WorldSettings::WorldScale;
			diff_offset.z /= -WorldSettings::WorldScale;
			//diff_offset.x *= (float)(2 * i);
			new FighterParts(diff_act, body_tr, VAdd(diff_offset, wing_offset), VAdd(body_data.rotation.at(i), wing_data.rotation.at(j)));

			// レンダラーとモデル、テクスチャマスクの設定
			ModelRenderer* diff_mr = new ModelRenderer(diff_act);
			diff_mr->SetScale(VGet(1.0f, 1.0f, 1.0f));
			diff_mr->SetModelHandle(p_diffModelHandles->at(m_diffID));
			diff_mr->AddTextureMask(m_difTxMask);
			diff_mr->AddTextureMask(m_canopyTxMask);
			diff_mr->AddTextureMask(m_emiTxMask);
		}
	}
}

// ディフューザーを変更
void ShowFighter::ChangeDiff()
{
	std::vector<ModelRenderer*> diff_mr_olds;

	for (auto act : p_diffActors)
	{
		// モデルの設定
		ModelRenderer* diff_mr_new = new ModelRenderer(act);
		diff_mr_new->SetScale(VGet(1.0f, 1.0f, 1.0f));
		diff_mr_new->SetModelHandle(p_diffModelHandles->at(m_diffID));
		diff_mr_new->AddTextureMask(m_difTxMask);
		diff_mr_new->AddTextureMask(m_canopyTxMask);
		diff_mr_new->AddTextureMask(m_emiTxMask);
	}

	for (auto act : p_diffActors)
	{
		// 古いモデルの消去
		ModelRenderer* diff_mr_old = act->GetComponent<ModelRenderer>();
		act->RemoveComponent(diff_mr_old);
	}
}

// ウィングをクリア
void ShowFighter::ClearWings()
{
	for (auto act : p_wingActors)
	{
		act->SetState(Actor::EDead);
	}
	p_wingActors.clear();
}

// ディフューザーをクリア
void ShowFighter::ClearDiffs()
{
	for (auto act : p_diffActors)
	{
		act->SetState(Actor::EDead);
	}
	p_diffActors.clear();
}
