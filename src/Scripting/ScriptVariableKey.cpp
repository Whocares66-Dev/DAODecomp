// The original translation unit of the object 0x004E8750..0x004E96B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ScriptingPCH.h"
#include "ScriptVariableKey.h"
#include "ScriptVariableNames.h"
#include <stddef.h>
#include "ECBase/ECString.h"
#include <vector>
#include "Math/VectorUA4f.h"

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

#include "NameEntryPool.h"
#include <string.h>

extern unsigned char g_scriptVarNamePoolInit;

extern NameEntryPool g_scriptVarNameEntryPool;

// Startup-constructed default slot element (0x00C2C110, members at 0x00C2C114; init 0x00ACEDF0, atexit 0x00AD5890).
template ScriptVariableNames::Slot ECBase::ECDynArray<ScriptVariableNames::Slot>::s_default;

#include <new>
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"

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

// From src/Scripting/0x004E8960_ScriptVariableKey_ScriptVariableKey_wstring.cpp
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

// FUNCTION: 0x00ACED90 `dynamic initializer for 'ScriptVariableNames::s_instance''
// FUNCTION: 0x00AD58B0 `dynamic atexit destructor for 'ScriptVariableNames::s_instance''
ScriptVariableNames ScriptVariableNames::s_instance;

// Startup-constructed entry list immediately following s_instance (0x00C3015C; init 0x00ACEDB0, atexit 0x00AD5880).
// FUNCTION: 0x00ACEDB0 `dynamic initializer for 's_scriptVarEntriesUnused''
// FUNCTION: 0x00AD5880 `dynamic atexit destructor for 's_scriptVarEntriesUnused''
static ECBase::ECDynArray<void *> s_scriptVarEntriesUnused(0);

// FUNCTION: 0x00ACEDF0 `dynamic initializer for 'ECBase::ECDynArray<ScriptVariableNames::Slot>::s_default''
// FUNCTION: 0x00AD5890 `dynamic atexit destructor for 'ECBase::ECDynArray<ScriptVariableNames::Slot>::s_default''
