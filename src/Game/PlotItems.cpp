#include "PlotItems.h"
#include "ItemLocation.h"
#include "DirtyFlaggable.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "ListItemLocation.h"

template <> void ECBase::ECDynArray<void *>::RemoveValue(void *const &value) throw();

inline DirtyFlaggable::~DirtyFlaggable()
{
    void *self = this;
    s_registry.RemoveValue(self);
}

// From src/Game/0x0080CFD0_PlotItems_Save.cpp
// FUNCTION: 0x0080CFD0
void PlotItems::Save(void *saveStruct)
{
    ItemLocation::SaveItemList(saveStruct, 0x3f53);
}

// FUNCTION: 0x0080CFF0
void PlotItems::Load(void *saveStruct)
{
    ItemLocation::LoadItemList(saveStruct, 0x3f53);
}

// FUNCTION: 0x0080D010
void PlotItems::SaveEmpty(void *saveStruct)
{
    ItemLocation::SaveEmptyItemList(saveStruct, 0x3f53);
}

// From src/Game/0x0080D030_PlotItems_PlotItems.cpp
// FUNCTION: 0x0080D030
PlotItems::~PlotItems()
{
}

// From src/Game/0x0080D0A0_PlotItems_PlotItems.cpp
// Candidate for 0x0080D0A0 PlotItems::PlotItems.

#include <vector>
#include "ItemLocation.h"
#include "ListItemLocation.h"
#include "DirtyFlaggableInline.h"
#include "PlotItems.h"

// FUNCTION: 0x0080D0A0
PlotItems::PlotItems(unsigned int owner) : ListItemLocation(owner)
{
}

// the exe shares this body with the other items-changed hooks (0x0080D1A0): it marks the list dirty
void PlotItems::OnItemAdded(void *)
{
    dirty = true;
}

// the exe shares this body with the other items-changed hooks (0x0080D1A0): it marks the list dirty
void PlotItems::OnItemRemoved(void *)
{
    dirty = true;
}
