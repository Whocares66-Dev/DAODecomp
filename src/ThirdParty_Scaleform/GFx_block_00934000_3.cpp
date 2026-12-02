#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <intrin.h>

struct Target;
struct Ops
{
    void(__fastcall *f0)(Target *self);
    void(__fastcall *f1)(Target *self, int arg);
};
struct Target
{
    char pad0[8];
    Ops *ops;
    char pad1[0x4c];
    unsigned char FUN_009B3C90(unsigned offset);
};
struct Counted
{
    int refs;
    char flag;
};
struct Holder
{
    char pad0[0x54];
    Counted *counted;
    Target *target;
    unsigned char Run(unsigned offset);
};

// Runs a query on the target with its ops bracketed; 0 if no target.

struct State
{
    int pad[6];
    int *args;
    int argCount;
};
void __cdecl FUN_009333D0(int *, const char *);
struct FUN_00934200Class
{
    bool FUN_00934200(unsigned);
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
typedef char *(__thiscall *Lookup)(State *, unsigned);
struct Reader
{
    int FUN_00983C00(int *);
};
struct Output
{
    void FUN_00983360();
};

// Checks a key code and stores the resulting boolean.

struct Ref
{
    int unk0, unk4, unk8, unkC;
    unsigned hash;
};
struct RefHolder
{
    int state;
    Ref *target;
    int rest[3];
    void Release();
};
struct FUN_00933D40_T
{
    FUN_00933D40_T *FUN_00933D40(const int *);
};
void __fastcall FUN_009808A0(int *);
struct Table
{
    int count;
    unsigned mask;
    RefHolder entries[1];
};
struct Key
{
    Ref *ref;
};
__forceinline bool Equal(Ref *const &r, Key *k)
{
    if (!r->unk8)
        FUN_009808A0((int *)r);
    return k->ref->unk8 == r->unk8;
}
// Removes a matching entry from the hash table and repairs its chain.

struct GASAsFunctionObject;

struct Entry
{
    int a, b, c;
};
struct ScaleformEntryList
{
    int pad0[0x2d];
    struct Container
    {
        int *entries;
        int FUN_00934B50(int last);
    } container;
    int count;
    int *FUN_00936190(int *__restrict out);
};

// Copies the current 12-byte entry, then removes it from the entry list.

struct Cursor
{
    unsigned char *current;
    int unk4;
    unsigned char *end;
    void FUN_00925520();
};
struct Object936F50
{
    int pad0[2];
    Cursor cursor;
    void FUN_00936F50(const double *value);
};

struct CursorRef
{
    unsigned current;
    unsigned capacity;
    void FUN_00925520();
};
struct Item
{
    unsigned char type;
    int unk04;
    int pad08;
    int refCount;
};
struct ItemHandle
{
    Item *ptr;
};
struct FUN_00936F80_this
{
    int pad0[2];
    unsigned current;
    int pad0c;
    unsigned capacity;
    void FUN_00936F80(ItemHandle *item);
};

class GASAsFunctionObject;

// Caller 0x0093DF70 supplies both fields by reference.
struct HashPair
{
    GASAsFunctionObject *const &key;
    const unsigned &value;
};

struct HashObject
{
    int next;
    GASAsFunctionObject *key;
    unsigned value;

    __forceinline HashObject(const HashObject &other) throw() : next(other.next), key(other.key), value(other.value)
    {
    }

    unsigned FUN_00961670(unsigned mask);
};

struct HashData
{
    unsigned count;
    unsigned mask;
    HashObject entries[1];
};

struct HashTable
{
    HashData *data;
    void FUN_00935940(unsigned capacity);
    void FUN_00937030(const HashPair &pair, unsigned hash);
};

// Inserts a pair into the hash table, relocating an occupied entry when
// necessary.

// From src/ThirdParty_Scaleform/0x009362A0_FUN_009362A0.cpp
// FUNCTION: 0x009362A0 GArrayDataBase<unsigned int>::GArrayDataBase
template GArrayDataBase<unsigned int>::GArrayDataBase(const GArrayDataBase<unsigned int> &);
