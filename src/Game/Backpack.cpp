#include "PCH/GamePCH.h"
#include "Backpack.h"
#include "Gff4/FieldIds.h"
#include "DirtyFlaggable.h"
#include "ECBase/ECDynArray.h"
#include "ItemLocation.h"
#include "ListItemLocation.h"
#include <vector>
#include "DirtyFlaggableInline.h"

// From src/Game/0x0080D120_Backpack_SaveSchema.cpp
// FUNCTION: 0x0080D120
void __cdecl Backpack::SaveSchema(Gff4::Template *schema, Gff4::RootedFile *file)
{
    ListItemLocation::AddSaveFieldsToSchema(schema, file, Gff4::FieldId::SavegameBackpack);
}

// From src/Game/0x0080D140_Backpack_Save.cpp
// FUNCTION: 0x0080D140
void Backpack::Save(Gff4::BlockRef *saveStruct)
{
    ListItemLocation::SaveItemList(saveStruct, Gff4::FieldId::SavegameBackpack);
}

// FUNCTION: 0x0080D160
void Backpack::Load(Gff4::BlockRef *saveStruct)
{
    ListItemLocation::LoadItemList(saveStruct, Gff4::FieldId::SavegameBackpack);
}

// From src/Game/0x0080D180_Backpack_SaveEmpty.cpp
// FUNCTION: 0x0080D180
void Backpack::SaveEmpty(Gff4::BlockRef *saveStruct)
{
    ItemLocation::SaveEmptyItemList(saveStruct, Gff4::FieldId::SavegameBackpack);
}

// FUNCTION: 0x0080D1A0
void Backpack::OnItemAdded(ItemMove *)
{
    dirty = true;
}

// From src/Game/0x0080D220_Backpack_Backpack.cpp

// From src/Game/0x0080D1B0_Backpack_Backpack.cpp
// FUNCTION: 0x0080D1B0
Backpack::~Backpack()
{
}

// FUNCTION: 0x0080D220
Backpack::Backpack(unsigned int owner, unsigned int arg2, unsigned int arg3) : ListItemLocation(owner)
{
}

// the exe shares this body with the other items-changed hooks (0x0080D1A0): it marks the list dirty
void Backpack::OnItemRemoved(ItemMove *)
{
    dirty = true;
}
