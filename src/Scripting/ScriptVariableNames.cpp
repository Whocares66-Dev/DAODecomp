#include "ScriptVariableNames.h"
#include "NameEntryPool.h"
#include "ECBase/ECString.h"
#include <string.h>
#include <vector>

unsigned char g_scriptVarNamePoolInit;
NameEntryPool g_scriptVarNameEntryPool(0x400);

// Startup-constructed default slot element (0x00C2C110, members at 0x00C2C114; init 0x00ACEDF0, atexit 0x00AD5890).
template ScriptVariableNames::Slot ECBase::ECDynArray<ScriptVariableNames::Slot>::s_default;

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
