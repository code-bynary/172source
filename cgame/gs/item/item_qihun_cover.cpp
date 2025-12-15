#include "../clstab.h"
#include "../actobject.h"
#include "../world.h"
#include "../item_list.h"
#include "item_qihun_cover.h"
#include "../player_imp.h"
#include "../template/itemdataman.h"
#include "../npcgenerator.h"

DEFINE_SUBSTANCE(qihun_cover_item,item_body,CLS_ITEM_QIHUN_COVER)

int
qihun_cover_item::OnUse(item::LOCATION l,gactive_imp * obj,unsigned int count)
{
	DATA_TYPE dt;
	const QIHUN_COVER_ESSENCE & ess = *(const QIHUN_COVER_ESSENCE *)world_manager::GetDataMan().get_data_ptr(_tid,ID_SPACE_ESSENCE,dt);
	ASSERT(&ess && dt == DT_QIHUN_COVER_ESSENCE);


	return 1;
}