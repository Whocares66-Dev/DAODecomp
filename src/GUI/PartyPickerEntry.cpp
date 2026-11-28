#include "PartyPickerEntry.h"

// PartyPickerEntry declares no destructor: the compiler-generated one (no
// vftable stores, as in the exe) is emitted here.

// FUNCTION: 0x00630EA0 PartyPickerEntry::~PartyPickerEntry
void EmitPartyPickerEntryDestructor(PartyPickerEntry *object)
{
    object->PartyPickerEntry::~PartyPickerEntry();
}
