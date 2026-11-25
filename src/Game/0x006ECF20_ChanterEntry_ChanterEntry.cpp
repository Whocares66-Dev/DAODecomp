#include "ChanterEntry.h"

// ChanterEntry declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x006ECF20 ChanterEntry::~ChanterEntry
void EmitChanterEntryDestructor(ChanterEntry* object)
{
    object->ChanterEntry::~ChanterEntry();
}
