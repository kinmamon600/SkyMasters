#include"Canvas.h"
#include"../ComponentUpdateOrder.h"

Canvas::Canvas(Actor* owner, short x, short y, short w, short h)
	:Component(owner, static_cast<int>(ComponentUpdateOrder::Behaviour))
{
	m_ter.m_x = x;
	m_ter.m_y = y;
	m_ter.m_w = w;
	m_ter.m_h = h;
}


// —Ìˆæ‚ÌŽæ“¾
Canvas::Territory Canvas::GetTerritory()
{
	return m_ter;
}