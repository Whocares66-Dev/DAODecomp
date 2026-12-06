// The original translation unit of ScriptVariableNames + ScriptVariableKey (0x004E7EF0..0x004E96B0).

#include "PCH/ScriptingPCH.h"
#include "ScriptVariableKey.h"
#include "ScriptVariableNames.h"
#include "NameEntryPool.h"
#include "ECBase/ECString.h"
#include "Gff4/FlatFile.h"
#include "Math/VectorUA4f.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <vector>

extern ECBase::ECString g_emptyString;

void *FUN_004C08D0(void *table, int key);

typedef ScriptVariableNames NameTable;
typedef NameTable::Entry NameEntry;

unsigned char g_scriptVarNamePoolInit;

// FUNCTION: 0x00ACED90 `dynamic initializer for 'ScriptVariableNames::s_instance''
// FUNCTION: 0x00AD58B0 `dynamic atexit destructor for 'ScriptVariableNames::s_instance''
ScriptVariableNames ScriptVariableNames::s_instance;

// Startup-constructed entry list immediately following s_instance (0x00C3015C; init 0x00ACEDB0, atexit 0x00AD5880).
// FUNCTION: 0x00ACEDB0 `dynamic initializer for 's_scriptVarEntriesUnused''
// FUNCTION: 0x00AD5880 `dynamic atexit destructor for 's_scriptVarEntriesUnused''
static ECBase::ECDynArray<void *> s_scriptVarEntriesUnused(0);

// FUNCTION: 0x00ACEDD0 `dynamic initializer for 'g_scriptVarNameEntryPool''
NameEntryPool g_scriptVarNameEntryPool(0x400);

// Startup-constructed default slot element (0x00C2C110, members at 0x00C2C114; init 0x00ACEDF0, atexit 0x00AD5890).
// FUNCTION: 0x00ACEDF0 `dynamic initializer for 'ECBase::ECDynArray<ScriptVariableNames::Slot>::s_default''
// FUNCTION: 0x00AD5890 `dynamic atexit destructor for 'ECBase::ECDynArray<ScriptVariableNames::Slot>::s_default''
template ScriptVariableNames::Slot ECBase::ECDynArray<ScriptVariableNames::Slot>::s_default;

__forceinline unsigned StringCRC(ECBase::ECString *str, int n)
{
    return Crc32Wide(const_cast<wchar_t *>(str->c_str()), n);
}

// FUNCTION: 0x004E7E80 ECBase::ECDynArray<ScriptVariableNames::Member>::ECDynArray

// FUNCTION: 0x004E7EF0
void ScriptVariableNames::RegisterEntry(Entry *entry)
{
    unsigned bucket = entry->nameCRC & 0xfff;
    entry->next = s_instance.buckets[bucket];
    s_instance.buckets[bucket] = entry;
    unsigned int n = s_instance.entries.size();
    for (int i = (int)n; i <= entry->id; ++i)
    {
        s_instance.entries.push_back(0);
    }
    if (s_instance.entries[entry->id] != 0)
    {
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

// The executable uses a void initializer with the key in ECX.
// FUNCTION: 0x004E8750
__declspec(noinline) void ScriptVariableKey::Init(void *tableArg, wchar_t *name, int modeArg)
{
    ScriptVariableKey *key = this;
    int length = wcslen(name);
    if (!g_scriptVarNamePoolInit)
        ScriptVariableNames::RegisterWellKnown();

    if (!*name)
    {
        key->mode = 0;
        key->table = 0;
        return;
    }

    key->table = (ScriptVariableNames *)tableArg;
    unsigned bucket = Crc32Wide(name, length);
    NameTable *inst = key->table;
    if (!inst)
        inst = &ScriptVariableNames::s_instance;
    bucket &= 0xfff;

    NameEntry *e = inst->buckets[bucket];
    while (e)
    {
        if (e->NameEquals_wcharptr((unsigned short *)name) != false)
        {
            key->mode = e->id;
            if (modeArg == 2)
            {
                ::ECBase::ECString *str = &e->name;
                str->Assign(name);
                e->nameCRC = StringCRC(str, str->size());
            }
            return;
        }
        e = e->next;
    }

    if (!modeArg)
    {
        key->mode = 0;
        return;
    }

    modeArg = 0;
    inst->entries.push_back(*(NameEntry **)&modeArg);
    key->mode = inst->entries.size() - 1;
    e = ScriptVariableNames::CreateEntry(key->table, name, key->mode, inst->buckets[bucket]);
    inst->buckets[bucket] = e;
    inst->entries[key->mode] = e;
}

// FUNCTION: 0x004E8960
void *ScriptVariableKey::ScriptVariableKey_wstring(void *table, ECBase::ECString *name_wstring, int mode)
{
    wchar_t *name = const_cast<wchar_t *>(name_wstring->c_str());
    Init(table, name, mode);
    return this;
}

// FUNCTION: 0x004E8EC0 ECBase::ECDynArray<ScriptVariableNames::Slot>::operator=
// FUNCTION: 0x004E9480
ScriptVariableNames::Group::Group(ECBase::ECDynArray<Slot> initial) : slots(0)
{
    slots = initial;
}

// FUNCTION: 0x004E9520
ScriptVariableNames::ScriptVariableNames() : entries(0), unk4010(0), group(ECBase::ECDynArray<Slot>(0))
{
    memset(buckets, 0, 0x4000);
}

// FUNCTION: 0x004E95B0
ScriptVariableNames::~ScriptVariableNames()
{
}
