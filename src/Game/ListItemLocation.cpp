#include "ListItemLocation.h"
#include <vector>
#include "ListItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ItemMove.h"
#include "CCItem.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "ECBase/ECDynArray.h"
#include "ItemLocation.h"

extern unsigned int g_inventoryFlags;

class FlagGuard {
public:
    unsigned int saved;
    FlagGuard() : saved(g_inventoryFlags) { g_inventoryFlags = g_inventoryFlags | 0x46; }
    ~FlagGuard() { g_inventoryFlags = saved; }
};

struct unk_ptr {};


// From src/Game/0x007CA500_ListItemLocation_CreateIterator.cpp
// FUNCTION: 0x007CA500
void* ListItemLocation::CreateIterator()
{
    return new ListItemIteratorImpl(&items);
}

// From src/Game/0x007CA730_ListItemLocation_LocationToPosition.cpp
// FUNCTION: 0x007CA730
void* ListItemLocation::LocationToPosition(void* outPosition, void* location)
{
    unsigned int* loc = (unsigned int*)location;
    float* __restrict out = (float*)outPosition;
    out[0] = (float)loc[0];
    location = (void*)loc[1];
    out[1] = (float)(unsigned int)location;
    out[2] = 0.0f;
    return outPosition;
}

// From src/Game/0x007CA770_ListItemLocation_ReAddItem.cpp
// FUNCTION: 0x007CA770
void ListItemLocation::ReAddItem(void* item)
{
    FlagGuard guard;
    Remove((CCItem*)item, -1);
    AddItemFindingPlace((CCItem*)item);
}

// From src/Game/0x007CA810_ListItemLocation_SaveItemList.cpp
// FUNCTION: 0x007CA810
void ListItemLocation::SaveItemList(void* blockRef, unsigned int arg)
{
    if (*(int*)blockRef != 0) {
        ItemLocation::SaveItemList(blockRef, arg);
        int value = maxItems.Get();
        ((Gff4::BlockRef*)blockRef)->SetInt32(0x3f62, &value);
    }
}

// From src/Data/0x007CAB80_ListItemLocation_GetSortMode.cpp
// FUNCTION: 0x007CAB80
int ListItemLocation::GetSortMode()
{
    return sortMode.Get();
}

// From src/Game/0x007CAB90_ListItemLocation_ListItemLocation.cpp
// FUNCTION: 0x007CAB90
ListItemLocation::~ListItemLocation()
{
    items.DeleteAllVirtual(0);
}
