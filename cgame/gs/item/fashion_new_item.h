#ifndef __ONLINEGAME_GS_ITEM_FASHION_NEW_ITEM_H__
#define __ONLINEGAME_GS_ITEM_FASHION_NEW_ITEM_H__

#include <stddef.h>
#include <octets.h>
#include <common/packetwrapper.h>
#include "../item.h"
#include "../config.h"
#include "item_addon.h"
#include "equip_item.h"
#include "../filter.h"
#include <arandomgen.h>
#include <crc.h>
#include "../player_imp.h"

#pragma pack(1)
struct fashion_new_item_essence 
{
	short require_level; // 1
	short cls; // 4096
	int unk1; // 0
	int unk2; // 0
	int durability; // 100
	int max_durability; // 100
	short unk3; // 8
	short unk4; // 1
	int unk5; // 1
	unsigned short color; // 19406
	unsigned short gender; // 1
	short unk6;
	char unk7; // 0
	char effect_indice; // 5	

	int addons_count;
	struct
	{
		int id;
		int value;
		int expire;
	} addons[3];
};
#pragma pack()

template <typename WRAPPER> WRAPPER & operator <<(WRAPPER & wrapper, const fashion_new_item_essence & ess)
{
	return wrapper.push_back(&ess,sizeof(ess));
}

template <typename WRAPPER> WRAPPER & operator >>(WRAPPER & wrapper, fashion_new_item_essence & ess)
{
	return wrapper.pop_back(&ess,sizeof(ess));
}

class fashion_new_item : public item_body
{
protected:
	ADDON_LIST _active_addon;
	ADDON_LIST _total_addon;	
	int	_addon_expire_date;
	unsigned short _modify_mask;
	int _color_mask;

public:
	fashion_new_item_essence _ess;
	DECLARE_SUBSTANCE(fashion_new_item);

	fashion_new_item()
	{
		_addon_expire_date = 0;	
		_crc = 0;
	}

public:
	virtual item_body* Clone() const { return  new fashion_new_item(*this); }
	virtual bool ArmorDecDurability(int) { return false;}
	virtual ITEM_TYPE GetItemType() {return ITEM_TYPE_NEW_FASHION; }
	virtual void GetDurability(int &dura,int &max_dura) { dura = 100; max_dura = 100; }

	virtual bool Save(archive & ar);
	virtual bool Load(archive & ar);

    virtual void InitFromShop(); 
	virtual void UpdateEssence();
	    
    virtual void DyeItem(int value) 
	{
		_ess.color = value & 0x7FFF;
		_color_mask = (_ess.color << 16);
	}

	unsigned short _crc;
	virtual unsigned short GetDataCRC() { return _crc; }
	void CalcCRC()
	{   
		_crc = crc16( (unsigned char *)&_ess, sizeof(_ess));
	}

	virtual void GetItemData(const void ** data, unsigned int &len)
	{
		*data = &_ess;
		len = sizeof(_ess);
	}
	virtual bool VerifyRequirement(item_list & list,gactive_imp* obj);
	virtual short GetIdModify() { return _modify_mask; }

	virtual int GetAddonExpireDate(){ return _addon_expire_date; }
	virtual int RemoveExpireAddon(int cur_t);
	virtual bool Sharpen(addon_data * addon_list, unsigned int count, int sharpener_gfx);

	void UpdateAddOn(const addon_data & data)
	{
		int mask = addon_manager::CheckAndUpdate(data,NULL);
		if(mask == addon_manager::ADDON_MASK_INVALID)
		{
			throw -120;
		}

		if(mask & addon_manager::ADDON_MASK_ACTIVATE)
		{
			_active_addon.push_back(data);
		}
	
		int tmp = addon_manager::GetExpireDate(data);
		if(tmp > 0)
		{
			if(_addon_expire_date == 0)
				_addon_expire_date = tmp;
			else if(_addon_expire_date > tmp)
				_addon_expire_date = tmp;				
		}		
	}

	virtual void OnActivate(item::LOCATION l,unsigned int pos,unsigned int count, gactive_imp* obj);
	virtual void OnDeactivate(item::LOCATION l,unsigned int pos,unsigned int count,gactive_imp* obj);	

protected:
	inline void OnRefreshItem();

	void UpdateAddOn()
	{
		_active_addon.clear();
		unsigned int i;
		for(i = 0; i < _total_addon.size(); i ++)
		{
			UpdateAddOn(_total_addon[i]);
		}

		if(_total_addon.size() > 0)
		{
			_ess.addons_count = _total_addon.size();
			for(i = 0; i < _total_addon.size(); i ++)
			{
				_ess.addons[i].id = _total_addon[i].id;
				_ess.addons[i].value = _total_addon[i].arg[0];
				_ess.addons[i].expire = _total_addon[i].arg[1];
			}
		}

	}

	inline void LoadAddOn()
	{
		ADDON_LIST::iterator it = _total_addon.begin();
		for(; it != _total_addon.end(); )
		_total_addon.erase(it);

		for(unsigned int i = 0; i < _ess.addons_count; i ++)
		{
			addon_data data;
			data.id = _ess.addons[i].id;
			data.arg[0] = _ess.addons[i].value;
			data.arg[1] = _ess.addons[i].expire;
			_total_addon.push_back(data);
		}

		UpdateAddOn();
	}

};

#endif

