
#include "../clstab.h"
#include "../world.h"
#include "../actobject.h"
#include "../item_list.h"
#include "../worldmanager.h"
#include "item_new_armor.h"
#include "item_addon.h"
#include "set_addon.h"
#include "equip_item.h"
#include "item.h"
#include <glog.h>

DEFINE_SUBSTANCE(new_armor_item,item_body,CLS_ITEM_NEW_ARMOR);

bool 
new_armor_item::Save(archive & ar)
{
	try
	{
		ar << _ess;
	}
	catch(...)
	{
		return false;
	}
	return true;
}


bool 
new_armor_item::Load(archive & ar)
{	
	_extra_addon = set_addon_manager::GetAddonList(_tid);
	try
	{	
		ar >> _ess;				
		UpdateEssence();			
		CalcCRC();
	}
	catch(...)
	{
		return false;
	}
	
	return true;
}

void 
new_armor_item::OnActivate(item::LOCATION l,unsigned int pos,unsigned int count, gactive_imp* obj)
{
	if(_extra_addon)
	{       
		for(unsigned int i = 0;i < _extra_addon->size(); i ++)
		{
			addon_manager::Activate((*_extra_addon)[i],NULL,obj);
		}
	}
	for(unsigned int i = 0;i < _active_addon.size(); i ++)
	{
		addon_manager::Activate(_active_addon[i],NULL,obj);
	}

	for(unsigned int i = 0;i < _refine_addon.size(); i ++)
	{
		addon_manager::Activate(_refine_addon[i],NULL,obj);
	}


	obj->ActivePetNoFeed(true);
}

void 
new_armor_item::OnDeactivate(item::LOCATION l,unsigned int pos,unsigned int count,gactive_imp* obj)
{
	if(_extra_addon)
	{
		for(unsigned int i = 0;i < _extra_addon->size(); i ++)
		{
			addon_manager::Deactivate((*_extra_addon)[i],NULL,obj);
		}
	}	

	for(unsigned int i = 0;i < _active_addon.size(); i ++)
	{
		addon_manager::Deactivate(_active_addon[i],NULL,obj);
	}

	for(unsigned int i = 0;i < _refine_addon.size(); i ++)
	{
		addon_manager::Deactivate(_refine_addon[i],NULL,obj);
	}

	obj->ActivePetNoFeed(false);
}

void
new_armor_item::UpdateEssence()
{
	DATA_TYPE dt;
	NEW_ARMOR_ESSENCE * ess = (NEW_ARMOR_ESSENCE*) world_manager::GetDataMan().get_data_ptr(_tid, ID_SPACE_ESSENCE, dt);
	if(!ess || dt != DT_NEW_ARMOR_ESSENCE) return;
	
	_ess.level = ess->require_level;
	_ess.race = ess->character_combo_id;

	_ess.strength = ess->require_strength;
	_ess.vitality = ess->require_tili;
	_ess.agility = ess->require_agility;
	_ess.energy = ess->require_energy;

	_ess.durability = ess->durability_min * 100;
	_ess.max_durability = ess->durability_max * 100;

	for (int i = 0; i < 16; i++)
	{
		_ess.name[i] = 0;
	}
	
	_ess.defense = ess->defence_high;
	_ess.armor = ess->armor_enhance_high;
	_ess.mp_enhance = ess->mp_enhance_high;
	_ess.hp_enhance = ess->hp_enhance_high;

	for(int i = 0;i < MAGIC_CLASS;i ++)
	{
		_ess.resistance[i] = ess->magic_defences[i].high;
	}

	_ess.max_slots = 4;
	for (int i = 0; i < 4; i++)
	{
		_ess.slots[i] = 0;
	}

	_ess.old_addons_count = 5;

	_ess.addon_refine_id = 0;
	_ess.addon_refine_value = 0;
	_ess.addon_refine_level = 0;

	for (int i = 0; i < 4; i++)
	{
		_ess.old_addons[i].id = 43270;
		_ess.old_addons[i].value = 2;
	}

	_ess.spirit_enable = 0;
	_ess.spirit_id = 0;
	_ess.spirit_level = 0;
	_ess.unk = 0;

	_ess.new_addons_count = 5;

	for (int i = 0; i < 5; i++)
	{
		_ess.new_addons[i].id = 11637;
		_ess.new_addons[i].value = 4;
	}	

}

