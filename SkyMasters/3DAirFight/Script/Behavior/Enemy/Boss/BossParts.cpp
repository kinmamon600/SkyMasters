// ライブラリ・ヘッダ
#include "BossParts.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"

// コンストラクタ
BossParts::BossParts(Actor* owner, Transform* tr, VECTOR pos, VECTOR rote, VECTOR sca)
	: MonoBehavior(owner), p_bossTr(tr), m_localPosition(pos), m_localRotate(rote), m_localScale(sca)
{
    // ボス本体の初期位置との差分
    /*VECTOR offset = VSub(pos, tr->GetPosition());

    // ボス本体の回転を逆変換
    VECTOR bossRot = tr->GetRotation();

    MATRIX invRot = MGetIdent();
    invRot = MMult(invRot, MGetRotZ(-bossRot.z * DX_PI / 180.0f));
    invRot = MMult(invRot, MGetRotY(-bossRot.y * DX_PI / 180.0f));
    invRot = MMult(invRot, MGetRotX(-bossRot.x * DX_PI / 180.0f));
    //invRot = MMult(MGetRotZ(-bossRot.z * DX_PI / 180.0f), invRot);
    //invRot = MMult(MGetRotY(-bossRot.y * DX_PI / 180.0f), invRot);
    //invRot = MMult(MGetRotX(-bossRot.x * DX_PI / 180.0f), invRot);

    // 相対位置に変換
    m_localPosition = VTransform(offset, invRot);*/
}

// 更新
void BossParts::Update()
{
	Transform* my_tr = m_owner->GetComponent<Transform>();

	MATRIX body_mat = p_bossTr->GetMatrix();
	MATRIX my_mat = my_tr->CreateTransformMatrix(m_localPosition, m_localRotate, m_localScale);
	my_mat = MMult(my_mat, body_mat);
	my_tr->SetMatrix(my_mat);

    //VECTOR position = my_tr->GetPosition();

    //printfDx("Local X:%f Y:%f Z:%f\n",
    //    m_localPosition.x, m_localPosition.y, m_localPosition.z);
    //
    //printfDx("World X:%f Y:%f Z:%f\n",
    //    position.x, position.y, position.z);
}