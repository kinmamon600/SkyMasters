#ifndef _SHOWFIGHTER_H
#define _SHOWFIGHTER_H

// ライブラリ・ヘッダ
#include <vector>
#include "Behavior/MonoBehavior.h"
#include "Component/ModelRenderer.h"

// 前方宣言
class Actor;
class FighterPickButtonManager;
class FighterDataLoader;

/// <summary>
/// 選択シーンの機体表示
/// </summary>
class ShowFighter : public MonoBehavior
{
public:
	// コンストラクタ
	ShowFighter(Actor* owner, FighterPickButtonManager* manager, FighterDataLoader* loader,
		std::vector<int>* body_h, std::vector<int>* wing_h, std::vector<int>* diff_h, 
		ModelRenderer::TextureMask dif_tm, ModelRenderer::TextureMask canopy_tm, ModelRenderer::TextureMask emi_tm);

	// デストラクタ
	~ShowFighter(){}

	// 更新
	void Update() override;

private:
	// ボディのID
	unsigned short m_bodyID = 0;

	// ウィングのID
	unsigned short m_wingID = 0;

	// ディフューザーのID
	unsigned short m_diffID = 0;

	// ボディのレンダラー 常に1つ
	ModelRenderer* p_bodyRenderer;

	// ウィングのアクター 数可変
	std::vector<Actor*> p_wingActors = {};

	// ディフューザーのアクター 数可変
	std::vector<Actor*> p_diffActors = {};
	
	// 入力によるパーツ選択のマネージャクラス
	FighterPickButtonManager* p_buttonManager;

	// 各パーツのモデルハンドル
	std::vector<int>* p_bodyModelHandles;
	std::vector<int>* p_wingModelHandles;
	std::vector<int>* p_diffModelHandles;

	// 機体のテクスチャマスク
	ModelRenderer::TextureMask m_difTxMask;
	ModelRenderer::TextureMask m_canopyTxMask;
	ModelRenderer::TextureMask m_emiTxMask;

	// 機体情報のローダー
	FighterDataLoader* p_fighterDataLoader;

	// 現在の回転角
	float m_rotationAngle = 0.0f;

	// 回転角速度
	const float m_rotationAngularVelocity = 60.0f;

	// ボディを変更
	void ChangeBody();

	// ウィングを変更
	void ChangeWing();

	// ディフューザーを変更
	void ChangeDiff();

	// ウィングをクリア
	void ClearWings();

	// ディフューザーをクリア
	void ClearDiffs();
};

#endif