// ライブラリ・ヘッダ
#include "FighterParts.h"
#include "Actor/Actor.h"
#include "Component/Transform.h"

// 更新
void FighterParts::Update()
{
	Transform* my_tr = m_owner->GetComponent<Transform>();

	my_tr->SetPosition(VAdd(p_bodyTr->GetPosition(), m_localPosition));
	my_tr->SetRotation(VAdd(m_localRotate, p_bodyTr->GetRotation()));
}
