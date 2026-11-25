#include "CSAreaList.h"

// The address library: CSAreaList::GetEntryCount (the entries' words at +0xB8/+0xBC of the area list).
// FUNCTION: 0x005FEAD0
unsigned CSAreaList::GetEntryCount()
{
    return entries.InlineSize();
}
