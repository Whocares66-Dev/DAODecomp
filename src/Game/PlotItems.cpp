#include "PCH/GamePCH.h"
#include "PlotItems.h"
#include "ItemLocation.h"
#include "DirtyFlaggable.h"
#include "ECBase/ECDynArray.h"
#include "ListItemLocation.h"
#include "Gff4/Template.h"
#include "Gff4/FieldIds.h"
#include <vector>
#include "DirtyFlaggableInline.h"

// FUNCTION: 0x0080CFB0
void __cdecl PlotItems::SaveSchema(Gff4::Template *schema, Gff4::RootedFile *file)
{
    ItemLocation::AddItemListToSchema(schema, file, Gff4::FieldId::SavegamePlotItems);
}

// From src/Game/0x0080CFD0_PlotItems_Save.cpp
// FUNCTION: 0x0080CFD0
void PlotItems::Save(Gff4::BlockRef *saveStruct)
{
    ItemLocation::SaveItemList(saveStruct, Gff4::FieldId::SavegamePlotItems);
}

// FUNCTION: 0x0080CFF0
void PlotItems::Load(Gff4::BlockRef *saveStruct)
{
    ItemLocation::LoadItemList(saveStruct, Gff4::FieldId::SavegamePlotItems);
}

// FUNCTION: 0x0080D010
void PlotItems::SaveEmpty(Gff4::BlockRef *saveStruct)
{
    ItemLocation::SaveEmptyItemList(saveStruct, Gff4::FieldId::SavegamePlotItems);
}

// From src/Game/0x0080D030_PlotItems_PlotItems.cpp
// FUNCTION: 0x0080D030
PlotItems::~PlotItems()
{
}

// From src/Game/0x0080D0A0_PlotItems_PlotItems.cpp
// Candidate for 0x0080D0A0 PlotItems::PlotItems.

// FUNCTION: 0x0080D0A0
PlotItems::PlotItems(unsigned int owner) : ListItemLocation(owner)
{
}

// the exe shares this body with the other items-changed hooks (0x0080D1A0): it marks the list dirty
void PlotItems::OnItemAdded(ItemMove *)
{
    dirty = true;
}

// the exe shares this body with the other items-changed hooks (0x0080D1A0): it marks the list dirty
void PlotItems::OnItemRemoved(ItemMove *)
{
    dirty = true;
}
