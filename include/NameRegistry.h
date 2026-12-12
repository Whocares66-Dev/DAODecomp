#pragma once
#include <wchar.h>

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

// The registry's strings are ECStrings: their constructor and destructor are ECString's out-of-line ones
// (0x004C0D90, 0x004C0DB0), which ~Entry44 and the other destructors call under an unwind frame.
typedef ECBase::ECString NameRegistryString;
class NameRegistry
{
  public:
    struct Slot
    {
        NameRegistryString name;
        int pad[3];
    };
    // One open-addressing hash slot (12 bytes) of the registry's lookup table.
    struct HashEntry
    {
        unsigned hash;
        int kind;
        int index;
    };
    class EntryBC;
    // 0x44 bytes: ~Entry44 0x00A32240 destroys the strings at +0x28 and +0x00
    class Entry44
    {
      public:
        NameRegistryString name; // +0x00
        int unk1C[3];            // +0x1C
        NameRegistryString text; // +0x28
        ~Entry44();
    };
    // 0x40 bytes: ~Entry40 0x00A322A0 destroys the strings at +0x20 and +0x04
    class Entry40
    {
      public:
        int unk0;                  // +0x00
        NameRegistryString first;  // +0x04
        NameRegistryString second; // +0x20
        int unk3C;                 // +0x3C
        // Folded with CombatTreeSetRecord's two-string destructor at 0x00A322A0.
        ~Entry40();
    };
    class Node;
    class Bucket;
    struct Block;
    unsigned HashName(const wchar_t *name);
    unsigned HashName(const NameRegistryString &name);
    int RemoveEntry(int kind, int index);
    void FreeTables();
    ~NameRegistry();
    int pad0;
    Slot *slots; // +0x04
    int pad8[2];
    Block *blocks;
    int pad14;
    NameRegistryString **p18;
    int pad1c[(0x3c - 0x1c) / 4];
    NameRegistryString names0[0x80];
    int pad6[2];
    ECBase::ECDynArray<void *> v0, v1, v2, v3, v4, v5;
    int pad2[2];
    ECBase::ECDynArray<void *> v6;
    ECBase::ECDynArray<NameRegistryString> vs7, vs8;
    ECBase::ECDynArray<void *> v7, v8, v9, v10, v11;
    ECBase::ECDynArray<NameRegistryString> vs9;
    int pad3[8];
    NameRegistryString w0, w1, w2, w3, w4;
    int pad4[2];
    unsigned *hashTable; // +0xFF0
    HashEntry *ptrFF4;
    int padFF8[(0x1400 - 0xff8) / 4];
    void *p1400;
    int pad1404[(0x1428 - 0x1404) / 4];
    EntryBC *items;
    int pad142c[(0x143c - 0x142c) / 4];
    Node *arr143c[0x10];
    int unk147c;
    Entry44 *p1480;
    int pad1484[2];
    NameRegistryString w14;
    Slot *p14a8;
    Entry40 *p14ac;
    int pad14b0[(0x14e8 - 0x14b0) / 4];
    NameRegistryString w15;
    int pad1504[(0x1518 - 0x1504) / 4];
    void *p1518;
    NameRegistryString *names;
    int pad1520[4];
    NameRegistryString w16;
    int pad154c;
    NameRegistryString w17;
    int pad156c[(0x9dc8 - 0x156c) / 4];
    void *ptr9dc8;
    int pad9dcc[(0x9dfc - 0x9dcc) / 4];
    NameRegistryString arr18[0x20];
    int padA17c;
    NameRegistryString w19;
    ECBase::ECDynArray<NameRegistryString> vs1a;
};
