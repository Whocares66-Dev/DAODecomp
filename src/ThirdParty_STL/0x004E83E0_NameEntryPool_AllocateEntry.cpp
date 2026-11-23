#include <new>
#define pad0 pad0; wstring()
#include "ScriptVariableNames/Entry.h"
#undef pad0
// Preserve the string construction performed by this allocation routine.
struct NameEntryConstruction { char pad0[0xC]; std::wstring name; };
class NameEntryPool { public: void* Allocate(); ScriptVariableNames::Entry* AllocateEntry(); };
// FUNCTION: 0x004E83E0
ScriptVariableNames::Entry* NameEntryPool::AllocateEntry() {
    void* p = Allocate();
    if (p) new (p) NameEntryConstruction;
    return (ScriptVariableNames::Entry*)p;
}
