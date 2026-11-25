#include "CodexEntry.h"

// CodexEntry declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x006F2B80 CodexEntry::~CodexEntry
void EmitCodexEntryDestructor(CodexEntry* object)
{
    object->CodexEntry::~CodexEntry();
}
