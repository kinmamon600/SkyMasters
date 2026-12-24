// ライブラリ・ヘッダ
#include "FighterAttack.h"
#include "World/WorldSettings.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"
#include "Component/PhysicsCollider.h"
#include "Component/ModelRenderer.h"
#include "Component/Input.h"
#include "Component/Sound.h"
#include "Behavior/Bullet.h"

// 銃口座標の追加
void FighterAttack::AddMuzzle(VECTOR pos)
{
	m_muzzlePositions.push_back(pos);
}

// 攻撃の更新
void FighterAttack::UpdateAttack()
{
	// 入力の取得
	Input* input = m_owner->GetComponent<Input>();

	// 通常攻撃
	if (input->GetButton(Input::Button::ZR))
	{
		int now_time = GetNowCount();

		if (input->GetButtonDown(Input::Button::ZR))
		{
			m_fireTime = now_time;
			NormalAttack();
		}

		if (now_time >= m_fireTime + m_firingInterval)
		{
			m_fireTime = now_time;
			NormalAttack();
		}
	}
}

// 通常攻撃
void FighterAttack::NormalAttack()
{
	// コンポーネントと自機情報の取得
	PhysicsCollider* pc = m_owner->GetComponent<PhysicsCollider>();
	VECTOR direction = pc->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	Transform* fighter_tr = m_owner->GetComponent<Transform>();
	MATRIX fighter_mat = fighter_tr->GetMatrix();

	// 弾のパラメータ設定
	BulletParameters bullet_params = m_normalBulletParams;
	bullet_params.velocity = VScale(direction, m_normalBulletParams.maxSpeed);

	for (unsigned short i = 0; i < m_muzzlePositions.size(); ++i)
	{
		// アクター生成
		Actor* bullet = new Actor(m_owner->GetGame());
		bullet->SetLayer(ActorLayer::PlayerBullet);

		// トランスフォームのアタッチと設定
		Transform* tr = new Transform(bullet);
		tr->SetMatrix(fighter_mat);

		VECTOR muzzle_pos = VTransform(m_muzzlePositions.at(i), fighter_mat);
		tr->SetPosition(muzzle_pos);

		// モデルのアタッチ
		ModelRenderer* renderer = new ModelRenderer(bullet);
		renderer->SetModelHandle(m_normalBulletParams.modelHandle);
		renderer->SetScale(VGet(0.03f, 0.03f, 0.08f));// 仮

		renderer->SetDiffuse(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
		renderer->SetSpecular(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
		renderer->SetEmissive(GetColorF(1.0f, 1.0f, 0.0f, 1.0f));
		renderer->SetAmbient(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
		renderer->SetSpecularPower(0.0f);

		// 弾ビヘイビアをアタッチ
		new Bullet(bullet, bullet_params);
	}

	// 発射SEの再生
	Sound* sound = m_owner->GetComponent<Sound>();
	sound->PlaySE(SE::Fighter_Shot);
}
