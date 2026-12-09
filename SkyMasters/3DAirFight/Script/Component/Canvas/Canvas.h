#pragma once
#include"DxLib.h"

#include"../Component.h"
#include"../ComponentUpdateOrder.h"

class Canvas : public Component
{
private:
	struct Territory  // •`‰æ—Ìˆæ
	{
		short m_x;	  // Œ´“_X
		short m_y;	  // Œ´“_Y
		short m_w;	  // •
		short m_h;	  // ‚‚³
	};

	// •`‰æ—Ìˆæ
	Territory m_ter;

public:
	Canvas(Actor* owner, short x, short y, short w, short h);
	
	~Canvas()override{}

	// —Ìˆæ‚Ìæ“¾
	Territory GetTerritory();
};