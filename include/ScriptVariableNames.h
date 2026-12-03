#pragma once
#include "ScriptVariableNames/String.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include <utility>

// One group of the name table: a word and the (id, id) pairs it holds (0x14 bytes).
struct ScriptVariableGroupItem
{
    int unk0;
    ECBase::ECDynArray<std::pair<unsigned int, unsigned int> > pairs;
    ScriptVariableGroupItem() : pairs(0)
    {
    }
};

// The name table (ScriptVariableNames::s_instance, constructor 0x004E9520,
// destructor 0x004E95B0).
class ScriptVariableNames
{
  public:
    struct Entry;
    // +0x00: the entries by id (the constructor builds it with
    // ECDynArray<?>::ECDynArray(unsigned int) 0x005D27A0; the destructor tidies
    // it with std::vector<void*>::_Tidy 0x0046C760)
    ECBase::ECDynArray<Entry *> entries;
    // +0x10: 4096 hash-bucket chains (CRC & 0xfff), cleared by the constructor's
    // memset of 0x4000 bytes
    union {
        Entry *buckets[4096];
        char names[0x4000];
    };
    int unk4010;
    // +0x4014 (INFERRED storage, not settled): the destructor erases a
    // std::map<unsigned int, ?> here (0x004E9370; its head at +0x4018) and
    // destroys an array at +0x4024 (0x004E8550); the constructor builds both
    // (0x004E9300, 0x004E9480). Settled when the constructor and destructor are
    // decompiled.
    Map<unsigned int, ECBase::ECDynArray<ScriptVariableGroupItem> > group;
    static ScriptVariableNames s_instance;
    static void RegisterEntry(Entry *entry);
    static void RegisterWellKnown();
    static Entry *CreateEntry(ScriptVariableNames *, wchar_t *, unsigned, Entry *);
    __forceinline Entry *GetEntry(unsigned index)
    {
        return entries[index];
    }
    ScriptVariableNames();
    ~ScriptVariableNames();
};

#include "ScriptVariableNames/Entry.h"
