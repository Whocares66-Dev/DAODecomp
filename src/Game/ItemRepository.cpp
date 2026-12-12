#include "PCH/GamePCH.h"
#include "ItemRepository.h"
#include "DirtyFlaggableInline.h"

// FUNCTION: 0x0080D2A0
ItemRepository::~ItemRepository()
{
}

// FUNCTION: 0x0080D2E0 [thunk]:ItemRepository::`vector deleting destructor'

// FUNCTION: 0x0080D2F0 ItemRepository::`scalar deleting destructor'

// FUNCTION: 0x0080D310
ItemRepository::ItemRepository(unsigned int owner) : ListItemLocation(owner)
{
}

// Both hooks share 0x0080D1A0 with Backpack and PlotItems.
void ItemRepository::OnItemAdded(ItemMove *)
{
    dirty = true;
}

void ItemRepository::OnItemRemoved(ItemMove *)
{
    dirty = true;
}
