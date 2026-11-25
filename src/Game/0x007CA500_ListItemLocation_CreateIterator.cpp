#include "ListItemIteratorImpl.h"  // verified class header (tools/adopt.py)



#include "ListItemLocation.h"

// FUNCTION: 0x007CA500
void* ListItemLocation::CreateIterator()
{
    return new ListItemIteratorImpl(&items);
}
