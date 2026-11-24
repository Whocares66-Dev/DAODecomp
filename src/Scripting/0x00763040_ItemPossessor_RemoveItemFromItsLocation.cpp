// Candidate for 0x00763040 ItemPossessor::RemoveItemFromItsLocation.
#include "ItemPossessor.h"
#define LOCSTRING_DTOR
#include "ItemMove.h"
#include <new>

// FUNCTION: 0x00763040
ItemMove ItemPossessor::RemoveItemFromItsLocation(void* item, int count) throw()
{
    void* volatile local = 0;
    return ItemLocation::RemoveItemFromItsLocation((CCItem*)item, count);
}
