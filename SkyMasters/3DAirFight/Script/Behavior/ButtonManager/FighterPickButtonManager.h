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
<<<<<<< HEAD
		const std::vector<Actor*>& body,
		const std::vector<Actor*>& wing,
		const std::vector<Actor*>& diffuser,
		const std::vector<int> bodyHandles,
		const std::vector<int> wingHandles,
		const std::vector<int> diffuserHandles,
=======
		std::vector<Actor*> body,
		std::vector<Actor*> wing,
		std::vector<Actor*> diffuser,
>>>>>>> main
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

private:
	// body.wing.diffの３つ
	const short partsNum = 3;

<<<<<<< HEAD
	//　各パーツのオブジェクト
	const std::vector<Actor* >& m_bodyObject;
	const std::vector<Actor*>& m_wingObject;
	const std::vector<Actor*>& m_diffObject;
=======
	std::vector<Actor*> m_bodyObject;
	std::vector<Actor*> m_wingObject;
	std::vector<Actor*> m_diffObject;
>>>>>>> main

	// 各パーツの画像ハンドル
	const std::vector<int> m_bodyHandles;
	const std::vector<int> m_wingHandles;
	const std::vector<int> m_diffuserHandles;

	int bodyID = 0;
	int wingID = 0;
	int diffuserID = 0;
	int spwID = 0;
	int pickParts = 0;

	FighterDataLoader& m_load;

	SceneBase* sb;

	enum RowParts
	{
		Body,
		Wing,
		Diffuser,
		//Spw,
	};
};