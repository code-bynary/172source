#ifndef __ONLINEGAME_GS_EASY_PRODUCE_H__
#define __ONLINEGAME_GS_EASY_PRODUCE_H__

#include <stddef.h>
#include <octets.h>
#include <common/packetwrapper.h>
#include "../item.h"
#include "../config.h"
#include "../filter.h"
#include <crc.h>

class easy_produce_item : public item_body
{
protected:

	virtual bool IsItemCanUse(item::LOCATION l) { return false;}
	virtual bool ArmorDecDurability(int) { return false;}
	virtual bool IsItemBroadcastUse() {return false;}
	virtual bool VerifyRequirement(item_list & list,gactive_imp* obj) { return false;}
	
public:
	DECLARE_SUBSTANCE(easy_produce_item);

	virtual item_body* Clone() const { return new easy_produce_item(*this); }

	virtual ITEM_TYPE GetItemType()
	{
		return ITEM_TYPE_EASYPRODUCE;
	}
private:
	virtual int OnUse(item::LOCATION l,gplayer_imp * obj,unsigned int count);
};

#endif
