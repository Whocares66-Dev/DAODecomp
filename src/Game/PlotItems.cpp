#include "PlotItems.h"
#include "ItemLocation.h"
#include "DirtyFlaggable.h"  // verified class header (tools/adopt.py)
#include "ListItemLocation.h"

template <>
void Core::VectorBase::VectorRemoveValue<void*>(void** value) throw();

inline DirtyFlaggable::~DirtyFlaggable()
{
    void* self = this;
    s_registry.VectorRemoveValue(&self);
}


// From src/Game/0x0080CFD0_PlotItems_Save.cpp
// FUNCTION: 0x0080CFD0
void PlotItems::Save(void* saveStruct)
{
    ItemLocation::SaveItemList(saveStruct, 0x3f53);
}

// FUNCTION: 0x0080CFF0
void PlotItems::Load(void* saveStruct)
{
    ItemLocation::LoadItemList(saveStruct, 0x3f53);
}

// FUNCTION: 0x0080D010
void PlotItems::SaveEmpty(void* saveStruct)
{
    ItemLocation::SaveEmptyItemList(saveStruct, 0x3f53);
}

// From src/Game/0x0080D030_PlotItems_PlotItems.cpp
// FUNCTION: 0x0080D030
PlotItems::~PlotItems()
{

}
