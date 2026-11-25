#include "ItemLocation.h"
#include "ListItemLocation.h"
#include "ItemRepository.h"
#include "dao_vc8_intrin.h"
#include "DirtyFlaggable.h"  // verified class header (tools/adopt.py)
#include "ItemIteratorHandle.h"  // verified class header (tools/adopt.py)
#include "ItemIteratorImpl.h"






// FUNCTION: 0x0069FA00
int ItemRepository::CountItemsIf(bool (*predicate)(void*)) {
 int count=0;
 ItemIteratorHandle handle(reinterpret_cast<ItemContainer*>(this));

while (handle.handle ? reinterpret_cast<ItemIteratorImpl*>(handle.handle)->IsValidBool() : false) { if (!handle.handle) break; void* item=reinterpret_cast<ItemIteratorImpl*>(handle.handle)->Current(); if(item && predicate(item)) ++count; if (!handle.handle) break; reinterpret_cast<ItemIteratorImpl*>(handle.handle)->Next(); }
 return count;
}
