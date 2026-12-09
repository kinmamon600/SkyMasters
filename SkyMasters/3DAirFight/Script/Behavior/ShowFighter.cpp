// ライブラリ・ヘッダ
#include "ShowFighter.h"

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
	ModelRenderer::TextureMask* dif_tm,
	ModelRenderer::TextureMask* canopy_tm,
	ModelRenderer::TextureMask* emi_tm)
	: MonoBehavior(owner), p_buttonManager(manager),
	  p_fighterDataLoader(loader),
	  p_bodyModelHandles(body_h),
	  p_wingModelHandles(wing_h),
	  p_diffModelHandles(diff_h),
	  p_difTxMask(dif_tm),
	  p_canopyTxMask(canopy_tm),
	  p_emiTxMask(emi_tm)
{
	// 自身にトランスフォームをアタッチ
	Transform* tr = new Transform(owner);
	tr->SetPosition(VGet(0.0f, -100.0f, 0.0f));

	// 自身にレンダラーをアタッチ
	p_bodyRenderer = new ModelRenderer(owner);
	//p_bodyRenderer->SetModelHandle(body_h->at(0));
	//p_bodyRenderer->AddTextureMask(*dif_tm);
	//p_bodyRenderer->AddTextureMask(*canopy_tm);
	//p_bodyRenderer->AddTextureMask(*emi_tm);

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
		Transform* wing_tr = new Transform(p_wingActors.at(i));

		// 座標と回転の設定
		new FighterParts(p_wingActors.at(i), body_tr, VGet(body_data.position.at(i).x, body_data.position.at(i).y, -body_data.position.at(i).z), body_data.rotation.at(i));

		// レンダラーとモデル、テクスチャマスクの設定
		ModelRenderer* wing_mr = new ModelRenderer(p_wingActors.at(i));
		wing_mr->SetModelHandle(p_wingModelHandles->at(m_wingID));
		wing_mr->AddTextureMask(*p_difTxMask);
		wing_mr->AddTextureMask(*p_canopyTxMask);
		wing_mr->AddTextureMask(*p_emiTxMask);

		// ディフューザーのアクターとモデルを生成
		for (unsigned short j = 0; j < wing_data.position.size(); ++j)
		{
			p_diffActors.push_back(new Actor(m_owner->GetGame()));
			Transform* diff_tr = new Transform(p_diffActors.at(j));

			// 座標と回転の設定
			VECTOR diff_offset = VAdd(body_data.position.at(i), wing_data.position.at(j));
			new FighterParts(p_diffActors.at(j), body_tr, VGet(diff_offset.x, diff_offset.y, -diff_offset.z), VAdd(body_data.rotation.at(i), wing_data.rotation.at(j)));

			// レンダラーとモデル、テクスチャマスクの設定
			ModelRenderer* diff_mr = new ModelRenderer(p_diffActors.at(j));
			diff_mr->SetModelHandle(p_diffModelHandles->at(m_diffID));
			diff_mr->AddTextureMask(*p_difTxMask);
			diff_mr->AddTextureMask(*p_canopyTxMask);
			diff_mr->AddTextureMask(*p_emiTxMask);
		}
	}
}

// ディフューザーを変更
void ShowFighter::ChangeDiff()
{
	for (auto act : p_diffActors)
	{
		// モデルの再設定
		ModelRenderer* diff_mr = act->GetComponent<ModelRenderer>();
		diff_mr->SetModelHandle(p_diffModelHandles->at(m_diffID));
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
