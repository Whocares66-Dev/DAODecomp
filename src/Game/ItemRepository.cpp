#include "ItemRepository.h"
#include "ItemLocation.h"
#include "ListItemLocation.h"
#include "dao_vc8_intrin.h"
#include "DirtyFlaggable.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "ItemIteratorHandle.h" // verified class header (tools/adopt.py)
#include "ItemIteratorImpl.h"

template <> void ECBase::ECDynArray<void *>::RemoveValue(void *const &value) throw();

inline DirtyFlaggable::~DirtyFlaggable()
{
    void *p = this;
    s_registry.RemoveValue(p);
}

// From src/Game/0x0069FA00_ItemRepository_CountItemsIf.cpp
// FUNCTION: 0x0069FA00
int ItemRepository::CountItemsIf(bool (*predicate)(void *))
{
    int count = 0;
    ItemIteratorHandle handle(reinterpret_cast<ItemLocation *>(this));

    while (handle.handle ? reinterpret_cast<ItemIteratorImpl *>(handle.handle)->IsValidBool() : false)
    {
        if (!handle.handle)
            break;
        void *item = reinterpret_cast<ItemIteratorImpl *>(handle.handle)->Current();
        if (item && predicate(item))
            ++count;
        if (!handle.handle)
            break;
        reinterpret_cast<ItemIteratorImpl *>(handle.handle)->Next();
    }
    return count;
}

// From src/Game/0x0080D2A0_ItemRepository_ItemRepository.cpp
// FUNCTION: 0x0080D2A0
ItemRepository::~ItemRepository()
{
}

// From src/Game/0x0080D310_ItemRepository_ItemRepository.cpp
#include <vector>
#include "DirtyFlaggableInline.h"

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
