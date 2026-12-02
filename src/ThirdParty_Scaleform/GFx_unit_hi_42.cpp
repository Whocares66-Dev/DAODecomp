namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Object;
struct RefTable
{
    void(__fastcall *add)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    RefTable *table;
};
struct Interface
{
    virtual void f0();
    virtual void f4();
    virtual int f8();
    virtual void fC();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual void f44();
    virtual bool f48();
};
struct Input
{
    char pad[0x78];
    char unk78;
};
struct GASPointObject : Object
{
    char pad[0x24];
    GASPointObject(Input *) throw();
    void FUN_009C6770(char *, char *);
};
inline void *operator new(unsigned, void *p) throw()
{
    return p;
}
struct GASValue
{
    void FUN_00984200(Object *);
};
struct State
{
    int unk0;
    GASValue *result;
    Interface *object;
    char pad[0xc];
    Input *input;
    int count;
    char *FUN_00983430(unsigned);
};
struct Value
{
    unsigned char type;
    int a, b, c;
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
void __fastcall FUN_00983480(Value *, void *, const Value *);
void __fastcall FUN_009C6770(GASPointObject *, void *, char *, char *);

struct DAOHashOwner
{
    char *table;
    int FUN_009D83D0(const unsigned char *);
};
struct Entry
{
    unsigned short a, b;
    int value;
};
struct PageTable
{
    unsigned count, capacity;
    int unk8;
    Entry **pages;
    void FUN_009D7930(unsigned);
};
__forceinline char *lookup(DAOHashOwner *hash, unsigned key)
{
    int i = hash->FUN_009D83D0((unsigned char *)&key);
    if (i < 0)
        return 0;
    return hash->table + 16 + i * 12;
}
// Checks two keys and appends their pair and value to a paged array.
// From src/ThirdParty_Scaleform/0x009DA170_FUN_009DA170.cpp
// FUNCTION: 0x009DA170
void __fastcall FUN_009DA170(char *self, void *, unsigned a, unsigned b, int value)
{
    DAOHashOwner *hash = (DAOHashOwner *)(self + 0x5c);
    if (lookup(hash, (unsigned short)a))
    {
        if (lookup(hash, (unsigned short)b))
        {
            PageTable *pages = (PageTable *)(self + 0x74);
            Entry e;
            e.a = a;
            e.b = b;
            e.value = value;
            unsigned index = pages->count >> 6;
            if (index >= pages->capacity)
                pages->FUN_009D7930(index);
            pages->pages[index][pages->count & 63] = e;
            ++pages->count;
        }
    }
}
