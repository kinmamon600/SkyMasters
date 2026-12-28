#pragma once
#include"../../Actor/Actor.h"
#include"../../Component/Component.h"
#include"../../Component/ComponentUpdateOrder.h"
#include"../../Component/Input.h"
#include"../../Scene/SceneBase.h"
#include"../../Loader/FighterDataLoader.h"

class FighterPickButtonManager : public Component
{
public:
	FighterPickButtonManager(Actor* owner,
		const std::vector<int> bodyHandles,
		const std::vector<int> wingHandles,
		const std::vector<int> diffuserHandles,
		std::vector<Actor*> body,
		std::vector<Actor*> wing,
		std::vector<Actor*> diffuser,
		FighterDataLoader& loader,
		SceneBase* base);

	void Update()override;

	// 選んだ機体だけ表示
	void BodyVisibleID();

	// 選んだ翼だけ表示
	void WingVisibleID();

	// 選んだディフューザーだけ表示
	void DiffuserVisibleID();

	// bodyIDを取得する
	short GetBodyID();

	// wingIDを取得する
	short GetWingID();

	// diffuserIDを取得する
	short GetDiffuserID();

	// 各パーツの座標を設定する
	void SetPartsPositions(unsigned short x1, unsigned short x2, unsigned short x3, unsigned short y);

private:
	// body.wing.diffの３つ
	const short partsNum = 3;

	std::vector<Actor*> m_bodyObject;
	std::vector<Actor*> m_wingObject;
	std::vector<Actor*> m_diffObject;

	// 各パーツの画像ハンドル
	const std::vector<int> m_bodyHandles;
	const std::vector<int> m_wingHandles;
	const std::vector<int> m_diffuserHandles;

	// 各パーツの画像の座標
	unsigned short m_partsPosX[3] = {};
	unsigned short m_partsPosY = 0.0f;

	int bodyID = 0;
	int wingID = 0;
	int diffuserID = 0;
	int spwID = 0;
	int pickParts = 0;

	FighterDataLoader& m_load;

	SceneBase* m_sb;

	enum RowParts
	{
		Body,
		Wing,
		Diffuser,
		//Spw,
	};
};