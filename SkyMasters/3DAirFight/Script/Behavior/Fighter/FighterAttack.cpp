// ライブラリ・ヘッダ
#include <vector>

#include "FighterAttack.h"
#include "Game/Game.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"
#include "Component/PhysicsCollider.h"
#include "Component/ModelRenderer.h"
#include "Component/Input.h"
#include "Component/Sound.h"
#include "Component/Camera.h"
#include "Behavior/Bullet.h"
#include "LockOnIcon.h"
#include "ReticleController.h"

// コンストラクタ
FighterAttack::FighterAttack(Actor* owner, Actor* cam_act, BulletParameters normal_bp, int lock_handle)
	: MonoBehavior(owner), p_cameraActor(cam_act), m_normalBulletParams(normal_bp)
{
	// ロックオンアイコンの生成
	p_lockOnIcon = new Actor(owner->GetGame());
	Camera* cam = cam_act->GetComponent<Camera>();
	unsigned int x = 0, y = 0;
	cam->GetDispCenter(&x, &y);
	new LockOnIcon(p_lockOnIcon, lock_handle, VGet(x, y, 0.0f));
}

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

	// ロックオン処理
	LockOn();

	// ロックオン対象の変更
	if (input->GetButtonDown(Input::Button::NORTH))
	{
		if (!m_lockedOnEnemies.empty())
		{
			ChangeLockOnTarget();
		}
	}

	// ロックオンアイコンの更新
	UpdateLockOnIcon();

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

// ロックオン
void FighterAttack::LockOn()
{
	// ロック済みの敵についてフラグリセット
	for (LockedOnEnemy& it : m_lockedOnEnemies)
	{
		it.isFound = false;
	}

	// 全アクターの参照取得
	std::vector<Actor*>& actors =  m_owner->GetGame()->GetAllActors();

	// 自機の座標の取得
	Transform* my_tr = m_owner->GetComponent<Transform>();
	VECTOR my_pos = my_tr->GetPosition();

	// 自機の正面方向ベクトルの取得
	PhysicsCollider* my_pc = m_owner->GetComponent<PhysicsCollider>();
	VECTOR forward_vec = my_pc->GetDirection(VGet(0.0f, 0.0f, -1.0f));

	// 自機のカメラコンポーネントの取得
	Camera* my_cam = p_cameraActor->GetComponent<Camera>();

	// ロックオン範囲の算出
	unsigned int disp_min_x = 0, disp_min_y = 0, disp_max_x = 0, disp_max_y = 0;
	my_cam->GetDispArea(&disp_min_x, &disp_min_y, &disp_max_x, &disp_max_y);

	unsigned int area_min_x = disp_min_x + (unsigned int)(((float)(disp_max_x - disp_min_x) * (1.0f - m_lockOnAreaScale)) / 2.0f);
	unsigned int area_max_x = area_min_x + (unsigned int)((float)(disp_max_x - disp_min_x) * m_lockOnAreaScale);
	unsigned int area_min_y = disp_min_y + (unsigned int)(((float)(disp_max_y - disp_min_y) * (1.0f - m_lockOnAreaScale)) / 2.0f);
	unsigned int area_max_y = area_min_y + (unsigned int)((float)(disp_max_y - disp_min_y) * m_lockOnAreaScale);

	// 特定範囲内の敵を判別して配列に格納
	for (auto act : actors)
	{
		// レイヤーが敵か判断
		if (act->GetLayer() != ActorLayer::Enemy) { continue; }

		// トランスフォームの取得
		Transform* enemy_tr = act->GetComponent<Transform>();
		if (enemy_tr == nullptr) { continue; }

		// 敵座標の取得
		VECTOR enemy_pos = enemy_tr->GetPosition();

		// レイによって壁裏判定
		Actor* ray_act = RayCast(enemy_pos, VSub(my_pos, enemy_pos));
		if (ray_act != nullptr)
		{
			if ((ray_act->GetLayer() == ActorLayer::Enemy) || (ray_act->GetLayer() == ActorLayer::Terrain))
			{
				continue;
			}
		}
		
		// 画面上座標の取得
		VECTOR disp_pos = my_cam->ConvPos2Disp(enemy_pos);

		// 範囲外の時は処理終了
		if (disp_pos.z < 0.0f || disp_pos.z > 1.0f) { continue; }
		if (disp_pos.x < area_min_x || disp_pos.x > area_max_x) { continue; }
		if (disp_pos.y < area_min_y || disp_pos.y > area_max_y) { continue; }

		// 配列に格納
		bool undiscovered = true;
		for (LockedOnEnemy& it : m_lockedOnEnemies)
		{
			if (it.actor == act)
			{
				it.isFound = true;
				undiscovered = false;
				break;
			}
		}

		if (undiscovered)
		{
			LockedOnEnemy lock_enemy{ act, true };
			m_lockedOnEnemies.push_back(lock_enemy);
		}
	}

	// ロックオン範囲から外れた敵を配列から除外
	for (auto it = m_lockedOnEnemies.begin(); it != m_lockedOnEnemies.end();)
	{
		if (!(it->isFound))
		{
			it = m_lockedOnEnemies.erase(it);
		}
		else
		{
			++it;
		}
	}
}

// ロックオンアイコンの更新
void FighterAttack::UpdateLockOnIcon()
{
	LockOnIcon* loi = p_lockOnIcon->GetComponent<LockOnIcon>();

	// ロックオン対象がいなければアイコンを非表示にして処理終了
	if (m_lockedOnEnemies.empty())
	{
		loi->ChangeDisp(false);
		return;
	}

	loi->ChangeDisp(true);

	// 自機のカメラコンポーネントの取得
	Camera* my_cam = p_cameraActor->GetComponent<Camera>();

	// ロックオンアイコンのターゲット座標更新
	Transform* enemy_tr = m_lockedOnEnemies.at(0).actor->GetComponent<Transform>();
	VECTOR disp_pos = my_cam->ConvPos2Disp(enemy_tr->GetPosition());

	loi->SetTarget(disp_pos);
}

// ロックオン対象の変更
void FighterAttack::ChangeLockOnTarget()
{
	// カメラを取得
	Camera* my_cam = p_cameraActor->GetComponent<Camera>();

	// レティクルのコントローラを取得
	ReticleController* reticle_ctrl = m_owner->GetComponent<ReticleController>();

	// レティクルの表示位置を取得
	VECTOR reticle_pos = reticle_ctrl->GetReticleDispPosition(1);

	// レティクルと一番距離の近い敵を探す
	auto it = std::min_element(
		m_lockedOnEnemies.begin() + 1,
		m_lockedOnEnemies.end(),
		[&reticle_pos, my_cam](LockedOnEnemy& a, LockedOnEnemy& b)
		{
			VECTOR a_pos = my_cam->ConvPos2Disp(a.actor->GetComponent<Transform>()->GetPosition());
			VECTOR b_pos = my_cam->ConvPos2Disp(b.actor->GetComponent<Transform>()->GetPosition());

			return VSize(VSub(a_pos, reticle_pos)) < VSize(VSub(b_pos, reticle_pos));
		}
	);

	// ロックオン対象に設定
	if (it != m_lockedOnEnemies.end())
	{
		std::swap(*m_lockedOnEnemies.begin(), *it);
	}
}
