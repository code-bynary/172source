#ifndef __ONLINEGAME_GS_NEW_ARMOR_H__
#define __ONLINEGAME_GS_NEW_ARMOR_H__

#include <stddef.h>
#include <octets.h>
#include <common/packetwrapper.h>
#include "../item.h"
#include "../config.h"
#include "item_addon.h"
#include "../filter.h"
#include "equip_item.h"
#include <crc.h>
#include "../player_imp.h"

struct new_armor_essence
{	
	short level;
	short race;
	short strength;
	short vitality;
	short agility;
	short energy;
	int durability;
	int max_durability;

	char name[16];
	int defense;
	int armor;
	int mp_enhance;
	int hp_enhance;
	int resistance[MAGIC_CLASS];

	int max_slots;
	int slots[4];

	int old_addons_count;

	int addon_refine_id;
	int addon_refine_value;
	int addon_refine_level;

	struct
	{
		int id;
		int value;
	} old_addons[4];

	short spirit_enable;
	unsigned int spirit_id;
	short spirit_level;
	char unk;

	int new_addons_count;

	struct
	{
		int id;
		int value;
	} new_addons[5];

};

template <typename WRAPPER> WRAPPER & operator <<(WRAPPER & wrapper, const new_armor_essence & ess)
{
	return wrapper.push_back(&ess,sizeof(ess));
}

template <typename WRAPPER> WRAPPER & operator >>(WRAPPER & wrapper, new_armor_essence & ess)
{
	return wrapper.pop_back(&ess,sizeof(ess));
}


class new_armor_item : public item_body
{
protected:
	ADDON_LIST _active_addon;
	ADDON_LIST _total_addon;

	ADDON_LIST _refine_addon;
	ADDON_LIST _refine_addon_total;

	const ADDON_LIST * _extra_addon;
public:
	new_armor_essence _ess;
	DECLARE_SUBSTANCE(new_armor_item);

	new_armor_item():_extra_addon(NULL)
	{
		memset(&_ess, 0, sizeof(_ess));
	}

	virtual void GetItemData(const void ** data, unsigned int &len)
	{
		*data = &_ess;
		len = sizeof(_ess);
	}

	unsigned short _crc;
	virtual unsigned short GetDataCRC() { return _crc; }
	void CalcCRC()
	{   
		_crc = crc16( (unsigned char *)&_ess, sizeof(_ess));
	}
	
	virtual bool Save(archive & ar);
	virtual bool Load(archive & ar);

	virtual bool ArmorDecDurability(int) { return false;}
	virtual void OnPutIn(item::LOCATION l,item_list & list,unsigned int pos,unsigned int count,gactive_imp* obj) 
	{
		//
	}
	
	virtual void OnTakeOut(item::LOCATION l,unsigned int pos,unsigned int count, gactive_imp* obj)
	{ 
		if(l == item::BODY) 
		{
			Deactivate(l,pos,count,obj);
		}
	}
	virtual ITEM_TYPE GetItemType() {return ITEM_TYPE_NEW_ARMOR; }
	virtual void GetDurability(int &dura,int &max_dura) { dura = 100; max_dura = 100; }

	virtual item_body* Clone() const { return  new new_armor_item(*this); }
	virtual bool VerifyRequirement(item_list & list,gactive_imp* obj)
	{
		return true;
	}

	virtual void OnActivate(item::LOCATION l,unsigned int pos,unsigned int count, gactive_imp* obj);
	virtual void OnDeactivate(item::LOCATION l,unsigned int pos,unsigned int count,gactive_imp* obj);
	virtual void UpdateEssence();

	inline short GetRefineLevel() { return _ess.addon_refine_level; }
	
	inline void RefreshEquip()
	{
		raw_wrapper rw;
		Save(rw);

		CalcCRC();
	}
	

};

#endif

