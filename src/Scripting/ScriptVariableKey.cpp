// The original translation unit of the object 0x004E8750..0x004E96B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
    NameTable *inst = reinterpret_cast<NameTable *>(key->table);
    if (!inst)
        inst = reinterpret_cast<NameTable *>(&ScriptVariableNames::s_instance);
    bucket &= 0xfff;

    NameEntry *e = inst->buckets[bucket];
    while (e)
    {
        if (reinterpret_cast<ScriptVariableNames::Entry *>(e)->NameEquals_wcharptr((unsigned short *)name) != false)
        {
            key->mode = e->id;
            if (modeArg == 2)
            {
                ::ECBase::ECString *str = reinterpret_cast< ::ECBase::ECString *>(&e->name);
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
    e = reinterpret_cast<NameEntry *>(ScriptVariableNames::CreateEntry(
        key->table, name, key->mode, reinterpret_cast<ScriptVariableNames::Entry *>(inst->buckets[bucket])));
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

// FUNCTION: 0x004E9480
ScriptVariableNames::Group::Group(ECBase::ECDynArray<Slot> initial) : slots(0)
{
    slots.std::vector<Slot>::operator=(initial);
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

// From src/Scripting/0x00702760_ScriptVariableKey_GetName.cpp
// FUNCTION: 0x00702760
ECBase::ECString ScriptVariableKey::GetName()
{
    ScriptVariableNames *names = table ? table : &ScriptVariableNames::s_instance;
    return ECBase::ECString(names->entries[mode]->GetName());
}

// From src/Scripting/0x00702930_ScriptVariableKey_GetName.cpp
// FUNCTION: 0x00702930
ECBase::ECString ScriptVariableKey::GetName() const
{
    int m = this->mode;
    void *t = this->table;
    void *p = FUN_004C08D0(t != 0 ? t : &ScriptVariableNames::s_instance, m);
    const ECBase::ECString &src = reinterpret_cast<ScriptVariableNames::Entry *>(p)->GetName();
    return ECBase::ECString(src);
}

// From src/Scripting/0x00702970_ScriptVariableKey_operator.cpp
// FUNCTION: 0x00702970
bool ScriptVariableKey::operator==(ScriptVariableKey *other)
{
    if (this->mode == other->mode && this->table == other->table)
    {
        return true;
    }
    if (this->table != other->table)
    {
        int m1 = this->mode;
        void *p = this->table;
        if (p == 0)
        {
            p = &ScriptVariableNames::s_instance;
        }
        int a = *(int *)((char *)FUN_004C08D0(p, m1) + 8);
        int m2 = other->mode;
        void *q = other->table;
        if (q == 0)
        {
            q = &ScriptVariableNames::s_instance;
        }
        int b = *(int *)((char *)FUN_004C08D0(q, m2) + 8);
        if (a == b)
        {
            void *p3 = this->table;
            int m3 = this->mode;
            if (p3 == 0)
            {
                p3 = &ScriptVariableNames::s_instance;
            }
            if (*(int *)((char *)FUN_004C08D0(p3, m3) + 0x28) == 0)
            {
                void *q3 = other->table;
                int m4 = other->mode;
                if (q3 == 0)
                {
                    q3 = &ScriptVariableNames::s_instance;
                }
                if (*(int *)((char *)FUN_004C08D0(q3, m4) + 0x28) == 0)
                {
                    return true;
                }
            }
            return GetName() == other->GetName();
        }
    }
    return false;
}

ScriptVariableNames ScriptVariableNames::s_instance;

// Startup-constructed entry list immediately following s_instance (0x00C3015C; init 0x00ACEDB0, atexit 0x00AD5880).
#pragma bss_seg(push, ".bss$sv0")

static ECBase::ECDynArray<void *> s_scriptVarEntriesUnused(0);

#pragma bss_seg(pop)
