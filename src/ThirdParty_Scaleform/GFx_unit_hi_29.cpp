class GASSoundObject
{
  public:
    GASSoundObject(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASSoundCtorFunction
{
  public:
    GASSoundObject *vfunction13(int arg);
};
// From src/ThirdParty_Scaleform/0x009B9AE0_FUN_009B9AE0.cpp
// FUNCTION: 0x009B9AE0
GASSoundObject *GASSoundCtorFunction::vfunction13(int arg)
{
    GASSoundObject *p = (GASSoundObject *)GMemory::Alloc(0x38);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASSoundObject(arg);
    }
    return 0;
}

struct Value
{
    unsigned char type;
    unsigned char p1, p2, p3;
    int rest[3];
    void FUN_00983360();
    Value *FUN_00982A50(const Value *);
};
struct Entry
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct State
{
    Value *top;
    Value *base;
    Value *end;
    char pad[8];
    int count;
};
struct Object
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void get(float *);
};
struct Context
{
    char pad[8];
    State state;
    char pad2[0x58];
    struct Movie *movie;
};
struct Table
{
    unsigned *data;
    Entry *FUN_00980310(const char *, int, unsigned);
};
struct Movie
{
    char pad[0x23c];
    Table table;
    char pad2[0x54];
    char flag;
};
struct GASValue
{
    char data[16];
};
struct Receiver
{
    char pad[16];
};
Object *__fastcall FUN_00930D10(Context *);
void __fastcall FUN_00925520(State *);
void __fastcall FUN_00926290(State *);
Value *__fastcall FUN_00982A50(Value *, void *, const Value *);
Entry *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
GASValue *__cdecl FUN_009BD810(GASValue *, Context *, float *);
void __cdecl FUN_009A44B0(Context *, void *, Entry **, int, int);
// Dispatches the onResize callback, optionally with a value on the stack.
// From src/ThirdParty_Scaleform/0x009BDA30_FUN_009BDA30.cpp
// FUNCTION: 0x009BDA30
void __fastcall FUN_009BDA30(Receiver *self, void *, Context *ctx)
{
    if (ctx->movie->flag == 1)
    {
        struct
        {
            float x, y, z, w;
        } vals;
        FUN_00930D10(ctx)->get(&vals.x);
        Value v;
        FUN_009BD810((GASValue *)&v, ctx, &vals.x);
        State *s = &ctx->state;
        ++s->top;
        if (s->top >= s->end)
            FUN_00925520(s);
        if (s->top)
            s->top->FUN_00982A50(&v);
        void *receiver = self ? (char *)self + 16 : 0;
        int index = (s->top - s->base) + s->count * 32 - 32;
        Movie *movie = ctx->movie;
        Entry *entry = movie->table.FUN_00980310("onResize", 8, 0);
        ++entry->refs;
        FUN_009A44B0(ctx, receiver, &entry, 1, index);
        Entry *e = entry;
        --e->refs;
        if (!e->refs)
            e->FUN_009802B0();
        if (s->top->type >= 5)
            s->top->FUN_00983360();
        --s->top;
        if (s->top < s->base)
            FUN_00926290(s);
        if (v.type >= 5)
            v.FUN_00983360();
    }
    else
    {
        void *receiver = self ? (char *)self + 16 : 0;
        Entry *entry = ctx->movie->table.FUN_00980310("onResize", 8, 0);
        ++entry->refs;
        FUN_009A44B0(ctx, receiver, &entry, 0, 0);
        Entry *e = entry;
        --e->refs;
        if (!e->refs)
            e->FUN_009802B0();
    }
}
