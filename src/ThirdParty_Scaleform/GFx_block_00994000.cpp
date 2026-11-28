
void __fastcall FUN_00924950(int *p);
volatile void *__fastcall FUN_00992100(volatile int *p);

struct GMemory
{
    static void *__stdcall Alloc(unsigned int);
};
unsigned *__fastcall FUN_009DC6D0(unsigned *);
struct GFxDrawingContext
{
    GFxDrawingContext();
};
struct FUN_009DBEF0_t;
struct Holder
{
    int pad[7];
    FUN_009DBEF0_t *object;
};
int __fastcall FUN_00991530(Holder *);
struct FUN_009DBEF0_t
{
    int pad[43];
    float a, b;
    short c;
    short pad2;
    void *operator new(unsigned int n)
    {
        return GMemory::Alloc(n);
    }
    FUN_009DBEF0_t() throw()
    {
        FUN_009DC6D0((unsigned *)this);
        ((GFxDrawingContext *)((char *)this + 0x1c))->GFxDrawingContext::GFxDrawingContext();
        a = -1.0f;
        c = 0;
        b = -1.0f;
    }
};
// Initializes the drawing object if absent, then finds or adds an entry.

struct Entry
{
    unsigned next;
    int *hash;
    unsigned value;
};
struct Table
{
    unsigned unk0, mask;
    Entry entries[1];
};
void __fastcall FUN_00924950(int *p);
struct HashTable
{
    Table *table;
    int FUN_00991DE0(unsigned **key, unsigned index);
    void FUN_009944D0(unsigned **key, unsigned hash);
    void FUN_00994650(unsigned **key);
};
// Updates a hash entry and its reference-counted value, or inserts it.

struct Table;
void __fastcall FUN_00924950(int *);
void __fastcall FUN_00993AD0(Table **);
struct Obj;
typedef void(__fastcall *Release)(Obj *, int);
struct Ops
{
    void *unk0;
    Release release;
};
struct Obj
{
    int unk0, unk4;
    Ops *ops;
};
struct Owner
{
    void FUN_009B0530(void *);
};
struct State
{
    Owner *owner;
    char pad4[0x10];
    int *unk14;
    char pad18[0x14];
    Obj *unk2C;
    char pad30[0x2C];
    Obj *unk5C;
    char pad60[0x1C];
    Obj *unk7C;
    char pad80[0x3C];
    Table *unkBC;
    char padC0[0xC];
    int *unkCC;
    char padD0[0x4];
    int *unkD4;
    char padD8[0x14];
    Obj *unkEC;
    char padF0[0x2C];
    Obj *unk11C;
    char pad120[0x1C];
    Obj *unk13C;
    char pad140[0x40];
    int *unk180;
    char pad184[0x14];
    Obj *unk198;
    char pad19C[0x2C];
    Obj *unk1C8;
    char pad1CC[0x1C];
    Obj *unk1E8;
    char pad1EC[0x40];
    int *unk22C;
    char pad230[0x14];
    Obj *unk244;
    char pad248[0x2C];
    Obj *unk274;
    char pad278[0x1C];
    Obj *unk294;
    char pad298[0x268];
    int *unk500;
    char pad504[0x428];
    void *unk92C;
};
// Releases owned resources.

struct FUN_009966E0_owner
{
    int pad[62];
    void FUN_009966C0();
    int *FUN_009966E0();
};

// From src/ThirdParty_Scaleform/0x00994650_FUN_00994650.cpp
// FUNCTION: 0x00994650
void HashTable::FUN_00994650(unsigned **key)
{
    unsigned *hash = key[0];
    unsigned h = *hash;
    Table *t = table;
    if (t)
    {
        int index = FUN_00991DE0(key, t->mask & h);
        if (index >= 0)
        {
            Entry *e = (Entry *)((unsigned *)t + index * 3 + 3);
            e->next = *hash;
            int **value = (int **)key[1];
            if (*value)
                ++**value;
            if (e->hash)
                FUN_00924950(e->hash);
            e->hash = *value;
            return;
        }
    }
    FUN_009944D0(key, h);
}
