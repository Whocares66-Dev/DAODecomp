#include "JournalEntry.h"

// JournalEntry declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x006EC320 JournalEntry::~JournalEntry
void EmitJournalEntryDestructor(JournalEntry* object)
{
    object->JournalEntry::~JournalEntry();
}
