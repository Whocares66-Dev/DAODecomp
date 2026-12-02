#include "gfx/GArray.h"
#include "gfx/GMemory.h"

struct Ref
{
    int count;
    char flag;
};
class FUN_009B3C50Class;
struct Ops
{
    void(__fastcall *first)(FUN_009B3C50Class *);
    void(__fastcall *second)(FUN_009B3C50Class *, int);
};
class FUN_009B3C50Class
{
  public:
    char pad[8];
    Ops *ops;
    bool FUN_009B3C50(unsigned);
};
class FUN_00934200Class
{
  public:
    char pad[0x54];
    Ref *ref;
    FUN_009B3C50Class *object;
    bool FUN_00934200(unsigned);
};
// Releases the reference when its flag is clear, then invokes operations on the
// retained object.

struct State
{
    int pad0[1];
    void *output;
    int pad8;
    int pad0c[3];
    int *args;
    int argCount;
};
void FUN_009333D0(int *, const char *);
char *__fastcall FUN_00983430(State *, void *, unsigned);
typedef char *(__thiscall *Lookup)(State *, unsigned);
struct Operand
{
    int FUN_00983C00(int *);
};
struct Holder
{
    unsigned char Run(unsigned);
};
struct Value
{
    void FUN_00983360();
};
// Forwards a parsed key argument into a key toggle check and records the
// result.

struct Node
{
    const char *text;
    void *manager;
    Node *lowercase;
    int refs;
    unsigned hash;
    void FUN_009808A0();
};

struct StringRef
{
    Node *node;
    __forceinline bool equals(const StringRef &other) const
    {
        if (!other.node->lowercase)
            other.node->FUN_009808A0();
        return node->lowercase == other.node->lowercase;
    }
};

struct Entry
{
    int next;
    StringRef key;
    int unk8, unkC, unk10;
    __forceinline bool matches(const StringRef *s) const
    {
        return s->equals(key);
    }
};
struct Table
{
    int unk0;
    unsigned mask;
    Entry entries[1];
};
struct HashTable
{
    Table *table;
    int FUN_00935150(const StringRef *const &key, unsigned index);
};
// Searches a chain for the key's value and returns its index.

class RefObj
{
  public:
    char pad[12];
    int unkC;
    void FUN_009802B0();
};
class RefThingCtor
{
  public:
    unsigned char tag;
    int FUN_00982CA0(char *);
    void *FUN_00983980(RefObj **, void *, int);
};
class ScaleformContext
{
  public:
    int FUN_00934930(void *, int);
    int FUN_00935650(RefThingCtor *);
};
void __cdecl FUN_009333D0(ScaleformContext *, const char *);
// Resolves a movie clip path from an object or a string.

struct Item
{
    int *ref;
    int unk4;
};
struct Array
{
    Item *items;
    unsigned size;
    void FUN_00924580(unsigned);
};
// Copies reference-counted entries from another array.

struct FUN_009362F0_State
{
    void *data;
    unsigned int unk4;
    unsigned int unk8;
    void Clear();
};

// Clears the buffer when its packed state permits release.

struct Owner936D10
{
    void FUN_00934BF0(int value);
    void *data;
};
// Forwards cleanup, then frees the stored allocation.

struct Cursor
{
    int current;
    int unk4;
    unsigned end;
    void FUN_00925520();
};
struct Owner
{
    int pad0[2];
    Cursor cursor;
    void FUN_00936EC0(int *);
};

struct BufferState
{
    unsigned char *current;
    int pad4;
    unsigned char *end;
    void FUN_00925520();
};
struct ScaleformWriter
{
    int pad0[2];
    BufferState buffer;
    void FUN_00936F20(unsigned char *value);
};

struct State;
void __fastcall FUN_00925520(State *s);

struct Target
{
    void FUN_00982B90(int v);
};

struct Owner936FC0
{
    int pad0[2];
    Target *cur;    // +0x08
    int pad1;       // +0x0c
    unsigned limit; // +0x10
    void Method(int *p);
};

// Steps the cursor by 0x10; past the limit, refills through FUN_00925520; then
// forwards *p to the cursor's target.

// From src/ThirdParty_Scaleform/0x00934DA0_GArrayDataBase_Resize.cpp
// FUNCTION: 0x00934DA0 GArrayDataBase<int>::Resize
template void GArrayDataBase<int>::Resize(UPInt);
