#include "Backpack.h"
#include "DirtyFlaggable.h"  // verified class header (tools/adopt.py)
#include "ItemLocation.h"
#include "ListItemLocation.h"

inline DirtyFlaggable::~DirtyFlaggable() throw()
{
    void* const value = this;
    s_registry.VectorRemoveValue(&value);
}


// From src/Game/0x0080D120_Backpack_SaveSchema.cpp
// FUNCTION: 0x0080D120
void __cdecl Backpack::SaveSchema(void* schema, void* arg2)
{
    ListItemLocation::AddSaveFieldsToSchema(schema, (unsigned int)arg2, 0x3f52);
}

// FUNCTION: 0x0080D160
void Backpack::Load(void* saveStruct)
{
    ListItemLocation::LoadItemList(saveStruct, 0x3f52);
}

// From src/Game/0x0080D180_Backpack_SaveEmpty.cpp
// FUNCTION: 0x0080D180
void Backpack::SaveEmpty(void* saveStruct)
{
    ItemLocation::SaveEmptyItemList(saveStruct, 0x3f52);
}

// From src/Game/0x0080D1B0_Backpack_Backpack.cpp
// FUNCTION: 0x0080D1B0
Backpack::~Backpack()
{
}
