#include "Backpack.h"
#include "DirtyFlaggable.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "ItemLocation.h"
#include "ListItemLocation.h"

inline DirtyFlaggable::~DirtyFlaggable() throw()
{
    void *const value = this;
    s_registry.RemoveValue(value);
}

// From src/Game/0x0080D120_Backpack_SaveSchema.cpp
// FUNCTION: 0x0080D120
void __cdecl Backpack::SaveSchema(void *schema, void *arg2)
{
    ListItemLocation::AddSaveFieldsToSchema(schema, (unsigned int)arg2, 0x3f52);
}

// From src/Game/0x0080D140_Backpack_Save.cpp
// FUNCTION: 0x0080D140
void Backpack::Save(void *saveStruct)
{
    ListItemLocation::SaveItemList(saveStruct, 0x3f52);
}

// FUNCTION: 0x0080D160
void Backpack::Load(void *saveStruct)
{
    ListItemLocation::LoadItemList(saveStruct, 0x3f52);
}

// From src/Game/0x0080D180_Backpack_SaveEmpty.cpp
// FUNCTION: 0x0080D180
void Backpack::SaveEmpty(void *saveStruct)
{
    ItemLocation::SaveEmptyItemList(saveStruct, 0x3f52);
}

// From src/Game/0x0080D1B0_Backpack_Backpack.cpp
// FUNCTION: 0x0080D1B0
Backpack::~Backpack()
{
}

// From src/Game/0x0080D220_Backpack_Backpack.cpp
#include <vector>
#include "ItemLocation.h"
#include "ListItemLocation.h"
#include "DirtyFlaggableInline.h"
#include "Backpack.h"

// FUNCTION: 0x0080D220
Backpack::Backpack(unsigned int owner, unsigned int arg2, unsigned int arg3) : ListItemLocation(owner)
{
}

// FUNCTION: 0x0080D1A0
void Backpack::OnItemAdded(void *)
{
    dirty = true;
}

// the exe shares this body with the other items-changed hooks (0x0080D1A0): it marks the list dirty
void Backpack::OnItemRemoved(void *)
{
    dirty = true;
}
