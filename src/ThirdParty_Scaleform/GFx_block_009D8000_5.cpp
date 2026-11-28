#include <intrin.h>

class ChunkedByteBuffer
{
  public:
    unsigned int size, count, unk8;
    unsigned char **chunks;
    void FUN_009D79A0(unsigned int);
};
// Writes a compact integer to a chunked byte buffer.

struct Key
{
    int a, b, c;
};
struct EntryObject
{
    bool FUN_009D8230(int, int, int);
};
struct Entry
{
    int next, hash;
    EntryObject *object;
    int unkC, value;
};
struct Table
{
    int pad[2];
    Entry entries[1];
};
struct Lookup
{
    Table *table;
    int FUN_009D9A30(Key *, int);
};
// Finds a matching entry in a hash chain.

#pragma intrinsic(_ReadWriteBarrier)
struct State
{
    char pad0[0x2c];
    unsigned char flags;
    char pad2d[3];
    int unk30[3];
    int unk3c;
};
struct Obj;
void __fastcall FUN_009471D0(State *);
void __fastcall FUN_009DBC30(State *);
struct ScaleformObject
{
    int unk0;
    char pad4[0x10];
    int unk14, unk18;
    char pad1c[0xc];
    int unk28, unk2c, unk30;
    char pad34;
    char unk35;
    void FUN_0094C2E0();
    void FUN_00946330(int *, int *);
    void FUN_00946840(int, int, int);
};
struct Obj
{
    char pad0[0x10];
    State *state;
    ScaleformObject object;
    char pad4c[0x40];
    bool unk8c;
    bool FUN_009DBC80(bool);
};
// Clears the active object state and updates its flag.

// From src/ThirdParty_Scaleform/0x009D8A20_FUN_009D8A20.cpp
// FUNCTION: 0x009D8A20
int __fastcall FUN_009D8A20(ChunkedByteBuffer **self, void *, unsigned int value)
{
    ChunkedByteBuffer *b = *self;
    unsigned int index = b->size >> 12;
    if (value <= 127)
    {
        unsigned char c = (unsigned char)(value * 2);
        if (index >= b->count)
            b->FUN_009D79A0(index);
        b->chunks[index][b->size & 4095] = c;
        ++b->size;
        return 1;
    }
    unsigned char c = (unsigned char)(value * 2 | 1);
    if (index >= b->count)
        b->FUN_009D79A0(index);
    b->chunks[index][b->size & 4095] = c;
    ++b->size;
    b = *self;
    index = b->size >> 12;
    value >>= 7;
    if (index >= b->count)
        b->FUN_009D79A0(index);
    b->chunks[index][b->size & 4095] = (unsigned char)value;
    ++b->size;
    return 2;
}

// From src/ThirdParty_Scaleform/0x009D9A30_FUN_009D9A30.cpp
// FUNCTION: 0x009D9A30
int Lookup::FUN_009D9A30(Key *key, int hash)
{
    Entry *e = &table->entries[hash];
    int index = hash;
    if (e->next != -2 && e->hash == hash)
    {
        do
        {
            if (e->hash == hash && e->object->FUN_009D8230(e->value, key->a, key->c))
                return index;
            index = e->next;
            if (index == -1)
                break;
            e = &table->entries[index];
        } while (true);
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x009DBC80_FUN_009DBC80.cpp
// FUNCTION: 0x009DBC80
bool Obj::FUN_009DBC80(bool value)
{
    if (object.unk28)
    {
        ScaleformObject *p = &object;
        if (p->unk0)
            p->FUN_0094C2E0();
        if (unk8c)
            FUN_009DBC30(state);
        State *st = state;
        if (p->unk28)
            p->FUN_00946330(st->unk30, &st->unk3c);
        FUN_009471D0(state);
        state->flags &= 0xef;
        p->unk2c = 0;
        p->unk30 = 0;
        p->unk28 = 0;
        p->unk35 = 0;
        _ReadWriteBarrier();
        p->FUN_00946840(p->unk14, p->unk18, 0);
        unk8c = value;
        return true;
    }
    return false;
}
