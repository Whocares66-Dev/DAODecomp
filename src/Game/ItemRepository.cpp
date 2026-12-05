#include "PCH/GamePCH.h"
#include "ItemRepository.h"
#include "ItemLocation.h"
#include "ListItemLocation.h"
#include "dao_vc8_intrin.h"
#include "DirtyFlaggable.h"
#include "ECBase/ECDynArray.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#include <vector>
#include "DirtyFlaggableInline.h"

template <> void ECBase::ECDynArray<void *>::RemoveValue(void *const &value) throw();

inline DirtyFlaggable::~DirtyFlaggable()
{
    void *p = this;
    s_registry.RemoveValue(p);
}

// From src/Game/0x0080D2A0_ItemRepository_ItemRepository.cpp
// FUNCTION: 0x0080D2A0
ItemRepository::~ItemRepository()
{
}

// From src/Game/0x0080D310_ItemRepository_ItemRepository.cpp

// FUNCTION: 0x0080D310
ItemRepository::ItemRepository(unsigned int owner) : ListItemLocation(owner)
{
}

// the exe shares this body with the other items-changed hooks (0x0080D1A0): it marks the list dirty
void ItemRepository::OnItemAdded(void *)
{
    dirty = true;
}

// the exe shares this body with the other items-changed hooks (0x0080D1A0): it marks the list dirty
void ItemRepository::OnItemRemoved(void *)
{
    dirty = true;
}
