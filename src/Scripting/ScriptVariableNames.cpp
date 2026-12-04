// The original translation unit of the object 0x004E7EF0..0x004E8750 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ScriptVariableNames.h"
#include "NameEntryPool.h"
#include "ECBase/ECString.h"
#include <string.h>
#include <vector>

unsigned char g_scriptVarNamePoolInit;

NameEntryPool g_scriptVarNameEntryPool(0x400);

// Startup-constructed default slot element (0x00C2C110, members at 0x00C2C114; init 0x00ACEDF0, atexit 0x00AD5890).
template ScriptVariableNames::Slot ECBase::ECDynArray<ScriptVariableNames::Slot>::s_default;

#include <new>
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"

// NONMATCHING: 175 bytes differ; VC8 colours entry/count the other way round (ebx/edi) and the exe's two inline size computations of the final entries[id] are not shared (219 vs 236 bytes)
// FUNCTION: 0x004E7EF0
void ScriptVariableNames::RegisterEntry(Entry *entry)
{
    unsigned bucket = entry->nameCRC & 0xfff;
    entry->next = s_instance.buckets[bucket];
    s_instance.buckets[bucket] = entry;
    int count = s_instance.entries.size();
    if (count <= entry->id)
    {
        Entry *empty = 0;
        do
        {
            s_instance.entries.push_back(empty);
            ++count;
        } while (count <= entry->id);
    }
    s_instance.entries[entry->id] = entry;
}

template __declspec(noinline) void std::vector<ScriptVariableNames::Entry *>::resize(size_type); // 0x0063D330

// Allocates a block of entries and appends its slots.
// FUNCTION: 0x004E8060
unsigned char NameEntryPool::Grow(unsigned int n)
{
    unsigned int count = n;
    if (count <= 1)
        count = 1;
    ScriptVariableNames::Entry *block =
        (ScriptVariableNames::Entry *)::operator new(count * sizeof(ScriptVariableNames::Entry));
    if (!block)
        return 0;
    blocks.push_back(block);
    unsigned int index = slots.InlineSize();
    slots.resize(index + count);
    for (unsigned int i = 0; i < count; ++i)
        slots[index + i] = block + i;
    return 1;
}

// FUNCTION: 0x004E8110
void *NameEntryPool::Allocate()
{
    ScriptVariableNames::Entry *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int capacity = slots.InlineSize();
        unsigned int used = inUse;
        if (used < capacity)
        {
            inUse = used + 1;
            result = slots[used];
        }
        else
        {
            if (capacity <= 1)
                capacity = 1;
            if (Grow(capacity))
            {
                used = inUse;
                inUse = used + 1;
                result = *(ScriptVariableNames::Entry **)slots.At(used);
            }
        }
        lock.Unlock();
    }
    return result;
}

// FUNCTION: 0x004E8350
NameEntryPool::NameEntryPool(unsigned int count) : blocks(0), slots(0), inUse(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

// FUNCTION: 0x004E83E0
ScriptVariableNames::Entry *NameEntryPool::AllocateEntry()
{
    ScriptVariableNames::Entry *entry = (ScriptVariableNames::Entry *)Allocate();
    if (entry)
    {
        new (entry) ScriptVariableNames::Entry;
    }
    return entry;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x004E8560
ScriptVariableNames::Entry *ScriptVariableNames::CreateEntry(ScriptVariableNames *table, wchar_t *name, unsigned id,
                                                             Entry *next)
{
    Entry *entry = g_scriptVarNameEntryPool.AllocateEntry();
    entry->id = id;
    entry->next = next;
    ECBase::ECString *text = &entry->name;
    text->Assign(name);
    entry->nameCRC = Crc32Wide(const_cast<wchar_t *>(text->c_str()), text->size());
    entry->ownerTable = (int)table;
    return entry;
}

// FUNCTION: 0x004E85C0
void ScriptVariableNames::RegisterWellKnown()
{
    g_scriptVarNamePoolInit = 1;
    memset(s_instance.buckets, 0, 0x4000);
    RegisterEntry(CreateEntry(0, L"", 0, 0));
    RegisterEntry(CreateEntry(0, L"AMBIENT_SYSTEM_STATE", 1, 0));
    RegisterEntry(CreateEntry(0, L"AREA_ID", 2, 0));
    RegisterEntry(CreateEntry(0, L"AMBIENT_ANIM_PATTERN", 3, 0));
    RegisterEntry(CreateEntry(0, L"CREATURE_SPAWN_DEAD", 4, 0));
    RegisterEntry(CreateEntry(0, L"AREA_PARTY_CAMP", 5, 0));
    RegisterEntry(CreateEntry(0, L"RUBBER_HOME_ENABLED", 6, 0));
    RegisterEntry(CreateEntry(0, L"RUBBER_HOME_LOCATION_X", 7, 0));
    RegisterEntry(CreateEntry(0, L"RUBBER_HOME_LOCATION_Y", 8, 0));
    RegisterEntry(CreateEntry(0, L"RUBBER_HOME_LOCATION_Z", 9, 0));
    RegisterEntry(CreateEntry(0, L"ITEM_CRUST", 10, 0));
    RegisterEntry(CreateEntry(0, L"PHYSICS_DISABLED", 0xb, 0));
    RegisterEntry(CreateEntry(0, L"PLC_AT_DEST_AREA_TAG", 0xc, 0));
    RegisterEntry(CreateEntry(0, L"ITEM_RUNE_ENABLED", 0xd, 0));
    RegisterEntry(CreateEntry(0, L"PROJECTILE_OVERRIDE", 0xe, 0));
    RegisterEntry(CreateEntry(0, L"RUNSCRIPT_VAR", 0xf, 0));
}
