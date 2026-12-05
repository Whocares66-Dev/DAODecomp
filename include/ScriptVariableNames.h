#pragma once
#include "ScriptVariableNames/String.h"
#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"
#include <map>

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
    // A list of 8-byte members; the default member has its first word 0.
    struct Member
    {
        int first;
        int second;
        Member() : first(0)
        {
        }
    };
    // 0x14 bytes: an id and its member list.
    struct Slot
    {
        unsigned short id;
        ECBase::ECDynArray<Member> members;
    };
    // +0x4014: a slot-list map by id (the destructor erases it with 0x004E9370) and
    // the default slot array at +0x4024 (0x004E8550); the constructor 0x004E9480 takes
    // the slot array by value.
    struct Group
    {
        std::map<unsigned int, ECBase::ECDynArray<Slot> > vectors;
        int unk0C; // the exe's map is 0x10 bytes; this compiler's is 0xc
        ECBase::ECDynArray<Slot> slots;
        Group(ECBase::ECDynArray<Slot> initial); // 0x004E9480
    };
    Group group;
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
