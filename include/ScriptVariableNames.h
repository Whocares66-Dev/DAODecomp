#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <map>

// The name table (ScriptVariableNames::s_instance, constructor 0x004E9520,
// destructor 0x004E95B0).
class ScriptVariableNames
{
  public:
    // The pool stores entries in 0x2C-byte slots.
    struct Entry
    {
        ScriptVariableNames *ownerTable;
        int id;
        unsigned nameCRC;
        ECBase::ECString name;
        Entry *next;
        bool NameEquals_wcharptr(const wchar_t *text) const;          // 0x004E7740
        bool NameEquals_wstring(const ECBase::ECString &other) const; // 0x004E7750
        const ECBase::ECString &GetName() const;
    };
    static Entry *GetEntryAt(ScriptVariableNames *table, unsigned int key); // 0x004C08D0

    // +0x00: the entries by id (the constructor builds it with
    // ECDynArray<?>::ECDynArray(unsigned int) 0x005D27A0; the destructor tidies
    // it with std::vector<void*>::_Tidy 0x0046C760)
    ECBase::ECDynArray<Entry *> entries;
    // +0x10: 4096 hash-bucket chains (CRC & 0xfff), cleared by the constructor's
    // memset of 0x4000 bytes
    Entry *buckets[4096];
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
    static Entry *CreateEntry(ScriptVariableNames *, const wchar_t *, unsigned, Entry *);
    __forceinline Entry *GetEntry(unsigned index)
    {
        return entries[index];
    }
    ScriptVariableNames();
    ~ScriptVariableNames();
};
