#include "gfx/GMemory.h"
#include "gfx/GFxStandardMemberTable.h"
#include <intrin.h>
#include <string.h>

unsigned __fastcall FUN_0097C0A0(unsigned **self, void *, unsigned **key, unsigned index);
bool __fastcall FUN_0097E140(unsigned **self, unsigned **, unsigned **key, unsigned char *value);

class GFxLog;
class GFxCharacter
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual GFxCharacter *vf40();
    GFxLog *FUN_00933EA0();
    virtual GFxLog *GetLog() const;
};

// Forwards the virtual slot 0x40 result to FUN_00933EA0.

class GFxASCharacter;
class GFxCharacterX
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual GFxCharacterX *v16();
    void Fn();
    bool FUN_0092B830(GFxASCharacter *);
    int pad[688];
    int *unkAC4;
    int unkAC8;
};
class GFxASCharacter : public GFxCharacterX
{
  public:
    void FUN_0097C1C0();
};
// Calls the base handler and clears a reference when the returned object
// accepts this character.

#pragma intrinsic(_ReadWriteBarrier)
struct Entry
{
    unsigned next, flags, value;
    short extra, pad;
    int pad2[4];
};
struct Header
{
    int unk0;
    unsigned mask;
    Entry entries[1];
};
struct Key
{
    unsigned flags, unk4, extra;
};
struct Table
{
    Header *header;
    unsigned Find(Key **key, unsigned index);
};
// Looks up a key in a bucket chain, comparing its tagged value and optional
// short payload.

#pragma float_control(precise, off, push)
// Updates position from the current pointer and optional bounds.

__forceinline unsigned Scan(int *p)
{
    unsigned limit = p[1], n = 0;
    int *q = p + 2;
    do
    {
        if (*q != -2)
            break;
        ++n;
        q += 8;
    } while (n <= limit);
    return n;
}
struct FUN_0097DF10
{
    int *items;
    int *Function(int *out);
};
// Finds the first occupied 32-byte entry and returns its owner and index.

struct Buffer
{
    unsigned *data;
    void FUN_0097E1A0(int value);
    void FUN_0097E300();
};

// Allocates an initial buffer or shrinks it when usage is low.

struct Tail
{
    int a, b, c;
    void FUN_00924FF0(const Tail &other);
};
struct CopyData
{
    int a, b, c, d, e;
    Tail tail;
    CopyData *FUN_0097EC80(const CopyData &other);
};

struct RefObj
{
    int unk0, unk4, unk8, unkC;
    unsigned unk10;
    void FUN_009802B0();
};
void FUN_0097E1A0();
void FUN_0097EB00();
RefObj *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
struct Pair
{
    RefObj **first;
    char *second;
};
__forceinline void Release(RefObj *p)
{
    --p->unkC;
    if (p->unkC == 0)
        p->FUN_009802B0();
}
__forceinline RefObj *MakeEntry(unsigned **strings, const char *text, int length, unsigned flags)
{
    return ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned)) FUN_00980310)(strings, text, length,
                                                                                              flags);
}
// Populates a table from the built-in string records.

struct FUN_0097F560Storage
{
    unsigned size;
    unsigned capacity;
};
struct FUN_0097F560Owner
{
    FUN_0097F560Storage *storage;
    void FUN_0097F3F0(int value);
    void FUN_0097F560();
};
// Checks whether the buffer should be allocated or resized.

// From src/ThirdParty_Scaleform/0x0097D960_FUN_0097D960.cpp
// FUNCTION: 0x0097D960
unsigned Table::Find(Key **key, unsigned index)
{
    unsigned result = index;
    Header *data = header;
    Entry *entry = data->entries + index;
    if (entry->next != 0xfffffffe)
    {
        unsigned mask = data->mask;
        unsigned value = entry->value;
        if ((entry->flags & 0x20000) != 0)
            value ^= (int)entry->extra;
        if ((value & mask) == index)
        {
            for (;;)
            {
                value = entry->value;
                if ((entry->flags & 0x20000) != 0)
                    value ^= (int)entry->extra;
                _ReadWriteBarrier();
                if ((value & mask) == index && entry->flags == (*key)->flags &&
                    ((entry->flags & 0x20000) == 0 || entry->extra == (short)(*key)->extra))
                    return result;
                result = entry->next;
                if (result == 0xffffffff)
                    break;
                entry = data->entries + result;
            }
        }
    }
    return -1;
}

#pragma float_control(pop)

// From src/ThirdParty_Scaleform/0x0097EAA0_FUN_0097EAA0.cpp
// FUNCTION: 0x0097EAA0
bool __fastcall FUN_0097EAA0(unsigned **self, void *, unsigned **key, unsigned char *value, bool flag)
{
    if (flag)
    {
        unsigned *data = *self;
        if (data)
        {
            unsigned hash = (*key)[4] & data[1];
            int index = FUN_0097C0A0(self, (void *)hash, key, hash);
            if (index >= 0)
            {
                unsigned char *entry = (unsigned char *)(data + index * 3 + 3);
                if (entry)
                {
                    if (value)
                        *value = entry[4];
                    return true;
                }
            }
        }
        return false;
    }
    return FUN_0097E140(self, key, key, value);
}
