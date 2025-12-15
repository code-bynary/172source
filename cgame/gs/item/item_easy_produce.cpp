#include "../clstab.h"
#include "../actobject.h"
#include "../world.h"
#include "../item_list.h"
#include "item_easy_produce.h"
#include "../player_imp.h"
#include "../template/itemdataman.h"
#include "../actsession.h"
#include "../npcgenerator.h"
#include <glog.h>

DEFINE_SUBSTANCE(easy_produce_item,item_body,CLS_ITEM_EASYPRODUCE)

int
easy_produce_item::OnUse(item::LOCATION l,gplayer_imp * obj,unsigned int count)
{
	DATA_TYPE dt;
	EASY_PRODUCE_ITEM_ESSENCE *ess = (EASY_PRODUCE_ITEM_ESSENCE*)world_manager::GetDataMan().get_data_ptr(_tid,ID_SPACE_ESSENCE,dt);
	if(ess && dt == DT_EASY_PRODUCE_ITEM_ESSENCE)
	{
		obj->AddSession(new session_easy_produce(obj, ess->id, ess->duration, ess->enable_produce_ui, ess->produce_times));
		obj->StartSession();
	}
	return -1;
}

