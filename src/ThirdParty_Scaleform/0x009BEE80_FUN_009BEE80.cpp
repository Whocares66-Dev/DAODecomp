struct Log;
struct RefCount;
struct Object;

struct Value
{
    unsigned char tag;
    int pad[3];
    int FUN_00983120(Log *);
    void FUN_00983360();
};

struct RefThingCtor
{
    unsigned char tag;
    int pad[3];
    RefThingCtor *FUN_00982C00(RefCount *);
};

struct Entry
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};

struct State
{
    Value *current;
    Value *start;
    Value *end;
    Value *previous;
    void *blocks;
    int count;
};

struct Context
{
    char pad[8];
    State stack;
    char pad20[0x58];
    Object *object;
};

struct Dispatch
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
    virtual bool f13(Object **, void *, Value *);
};

struct Holder
{
    char pad[0x10];
    Dispatch dispatch;
};

struct Object
{
    char pad[0x64];
    char member[0x1d8];
    unsigned *table;
    char pad240[0x50];
    Holder *holder;
};

void __fastcall FUN_00925520(State *);
void __fastcall FUN_00926290(State *);
Value *__fastcall FUN_00982A50(Value *, void *, const RefThingCtor *);
Entry *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
void FUN_009A44B0(Context *, void *, Entry **, int, int);

typedef Value *(__thiscall *CopyValue)(Value *, const RefThingCtor *);
typedef Entry *(__thiscall *Intern)(unsigned **, const char *, int, unsigned);

// Resolves the focus handler and invokes onSetFocus with the old and new focus.
// FUNCTION: 0x009BEE80
void FUN_009BEE80(Context *ctx, RefCount *oldFocus, RefCount *newFocus)
{
    Value value;
    value.tag = 0;
    if (ctx->object->holder->dispatch.f13(&ctx->object, ctx->object->member, &value))
    {
        int object = value.FUN_00983120((Log *)ctx);
        if (object && object + 0x10)
        {
            if (newFocus)
            {
                RefThingCtor temp;
                RefThingCtor *p = temp.FUN_00982C00(newFocus);
                State *first = &ctx->stack;
                ++first->current;
                if (first->current >= first->end)
                    FUN_00925520(first);
                if (first->current)
                    ((CopyValue)FUN_00982A50)(first->current, p);
                if (temp.tag >= 5)
                    ((Value *)&temp)->FUN_00983360();
            }
            else
            {
                ++ctx->stack.current;
                if (ctx->stack.current >= ctx->stack.end)
                    FUN_00925520(&ctx->stack);
                if (ctx->stack.current)
                    ctx->stack.current->tag = 1;
            }

            State *s = &ctx->stack;
            if (oldFocus)
            {
                RefThingCtor temp;
                RefThingCtor *p = temp.FUN_00982C00(oldFocus);
                ++s->current;
                if (s->current >= s->end)
                    FUN_00925520(s);
                if (s->current)
                    ((CopyValue)FUN_00982A50)(s->current, p);
                if (temp.tag >= 5)
                    ((Value *)&temp)->FUN_00983360();
            }
            else
            {
                ++s->current;
                if (s->current >= s->end)
                    FUN_00925520(s);
                if (s->current)
                    s->current->tag = 1;
            }

            int index = (s->current - s->start) + s->count * 32 - 32;
            Object *owner = ctx->object;
            Entry *entry = ((Intern)FUN_00980310)(&owner->table, "onSetFocus", 10, 0);
            ++entry->refs;
            FUN_009A44B0(ctx, (void *)(object + 0x10), &entry, 2, index);
            Entry *node = entry;
            if (--node->refs == 0)
                node->FUN_009802B0();

            int i = 2;
            do
            {
                if (s->current->tag >= 5)
                    s->current->FUN_00983360();
                --s->current;
                if (s->current < s->start)
                    FUN_00926290(s);
            } while (--i);
        }
    }
    if (value.tag >= 5)
        value.FUN_00983360();
}
