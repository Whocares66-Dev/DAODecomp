// The original translation unit of the object 0x004E77E0..0x004E7EF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ScriptVariableKey.h"
#include "ScriptVariableNames.h"
#include <stddef.h>
#include "ECBase/ECString.h"
#include <vector>
#include "Math/VectorUA4f.h"
#include "NameEntryPool.h"
#include <new>
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"

extern ECBase::ECString g_emptyString;

void *FUN_004C08D0(void *table, int key);

namespace
{
typedef ScriptVariableKey StdLayoutClass0;

typedef char StdOffset0_table[offsetof(StdLayoutClass0, table) == 0x0 ? 1 : -1];

typedef char StdOffset0_mode[offsetof(StdLayoutClass0, mode) == 0x4 ? 1 : -1];

} // namespace

typedef ScriptVariableNames NameTable;

typedef NameTable::Entry NameEntry;

extern unsigned char g_scriptVarNamePoolInit;

__forceinline unsigned StringCRC(ECBase::ECString *str, int n)
{
    return Crc32Wide(const_cast<wchar_t *>(str->c_str()), n);
}

// From src/Scripting/0x004E77E0_ScriptVariableKey_NameEquals_wstring.cpp
// FUNCTION: 0x004E77E0
bool ScriptVariableKey::NameEquals_wstring(ECBase::ECString *other)
{
    if (mode == 0 && table == 0)
        return other->operator==(g_emptyString);
    return (table ? table : &ScriptVariableNames::s_instance)->GetEntry(mode)->NameEquals_wstring(other);
}

// FUNCTION: 0x004E7850
template <> inline __declspec(noinline) void *ECBase::ECDynArray<void *>::At(unsigned int index)
{
    if (index < InlineSize())
        return &CheckedAt(index);
    return &s_default;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<void *>::*const g_emit_VoidPtr_At)(unsigned int) =
    &ECBase::ECDynArray<void *>::At;

// FUNCTION: 0x004E78B0
void NameEntryPool::ReleaseEntry(ScriptVariableNames::Entry **p)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = slots.IndexOf(*p);
    if (idx == 0xffffffff)
        return;
    if (idx >= inUse)
        return;
    (*p)->~Entry();
    --inUse;
    slots[idx] = slots[inUse];
    slots[inUse] = *p;
    *p = 0;
}

// FUNCTION: 0x004E79D0
void NameEntryPool::ReleaseAllEntries()
{
    unsigned int i = 0;
    if (inUse > 0)
    {
        do
        {
            ReleaseEntry(&slots[i]);
            ++i;
        } while (i < inUse);
    }
    inUse = 0;
}

// FUNCTION: 0x004E7A20
NameEntryPool::~NameEntryPool()
{
    ReleaseAllEntries();
    for (unsigned int i = 0; i < blocks.size(); ++i)
        ::operator delete(blocks[i]);
}

template __declspec(noinline) void std::vector<ScriptVariableNames::Entry *>::resize(size_type); // 0x0063D330

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
