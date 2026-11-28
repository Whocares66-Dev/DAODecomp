#include <windows.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include <new>
#include "GASFnCall.h" // verified class header (tools/adopt.py)

struct Ref
{
    int unk0, unk4;
    volatile LONG unk8;
};
struct Entry
{
    int unk0, unk4;
    void(__fastcall **unk8)(Entry *, int);
};
struct Data
{
    char pad0[0x10];
    Ref *unk10;
    Entry *unk14;
    char pad18[8];
    Entry *unk20;
    Entry *unk24;
};
// Releases three entries and a reference-counted allocation, then destroys the
// base.
// From src/ThirdParty_Scaleform/0x009179B0_FUN_009179B0.cpp
// FUNCTION: 0x009179B0
void __fastcall FUN_009179B0(Data *p)
{
    Entry *e = p->unk24;
    if (e)
        e->unk8[1](e, 0);
    e = p->unk20;
    if (e)
        e->unk8[1](e, 0);
    e = p->unk14;
    if (e)
        e->unk8[1](e, 0);
    Ref *r = p->unk10;
    if (InterlockedExchangeAdd(&r->unk8, -1) - 1 == 0)
        GMemory::Free(r);
    ((GRefCountBaseImpl *)p)->GRefCountBaseImpl::~GRefCountBaseImpl();
}

class GFxASCharacter;
class GASStringContext;
class GASString;
struct GFxHandler
{
    char pad0[8];
    struct RefVTable
    {
        void(__thiscall *add)(GFxHandler *);
        void(__fastcall *release)(GFxHandler *, int);
    } *unk8;
    int unkC;
    struct CallVTable
    {
        void *pad[11];
        bool(__thiscall *call)(void *, GASStringContext *, unsigned *, bool);
    } *unk10;
};
struct GFxCharacterVTable
{
    void *pad0[54];
    GFxHandler *(__thiscall *get)(GFxASCharacter *);
    void *padDC[4];
    unsigned(__thiscall *flags)(GFxASCharacter *);
};
struct GFxASCharacterView
{
    GFxCharacterVTable *table;
};
class GFxASCharacter
{
  public:
    int FUN_0097ED00(unsigned *);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
};
extern bool __cdecl FUN_0097BA20(unsigned *, int);
// Tests a character flag and otherwise delegates to its handler.
// From src/ThirdParty_Scaleform/0x0097F0C0_FUN_0097F0C0.cpp
// FUNCTION: 0x0097F0C0
bool GFxASCharacter::HasMember(GASStringContext *a, const GASString &name, bool c)
{
    unsigned *b = (unsigned *)&name;

    if (FUN_0097BA20(b, 0))
    {
        GFxASCharacter *owner = (GFxASCharacter *)((char *)this - 0x6c);
        int index = owner->FUN_0097ED00(b);
        if (index != -1 && index <= 31 && ((1 << index) & ((GFxASCharacterView *)owner)->table->flags(owner)))
            return true;
    }
    GFxASCharacter *owner = (GFxASCharacter *)((char *)this - 0x6c);
    GFxHandler *handler = ((GFxASCharacterView *)owner)->table->get(owner);
    if (handler)
    {
        handler->unk8->add(handler);
        bool result = handler->unk10->call(&handler->unk10, a, b, c);
        handler->unk8->release(handler, 0);
        return result;
    }
    return false;
}

struct Object;
struct Dispatch
{
    void(__thiscall *retain)(Object *);
    void(__fastcall *release)(Object *, int);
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
    virtual void invoke(void *, int, int) throw();
    int unk4;
    Dispatch *unk8;
};
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct Value
{
    unsigned char type;
    int rest[3];
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
struct Block
{
    int pad[2];
    char *end;
    char *begin;
    int pad10[3];
    int count;
};
struct Wrapper
{
    Object *object;
    int unk4;
    void FUN_00980CD0(int, int) throw();
};
struct ExecutionState
{
    int pad0;
    Value *result;
    Interface *object;
    Wrapper wrapper;
    int pad14;
    Block *block;
    int count;
    char *FUN_00983430(unsigned);
};
void __fastcall FUN_00980BA0(char *, void *, void *, unsigned char) throw();
void __fastcall FUN_00980BF0(void *) throw();
void __fastcall FUN_00980CD0(Wrapper *, void *, int, int) throw();
char *__fastcall FUN_00983430(ExecutionState *, void *, unsigned);
void __fastcall FUN_00983480(Value *, void *, const Value *);
void *__fastcall FUN_0099AD70(Interface *);
inline GASFnCall::GASFnCall(int r, int o, int b, int n, int i) : unk04(r), unk08(o)
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = b;
    unk1C = n;
    unk20 = i;
}
inline GASFnCall::~GASFnCall()
{
    FUN_00980BF0(&unk0C);
}
// Invokes a function with arguments from the current execution state.
// From src/ThirdParty_Scaleform/0x00981220_FUN_00981220.cpp
// FUNCTION: 0x00981220
void FUN_00981220(ExecutionState *self)
{
    Object *a = 0;
    Object *b = 0;
    Interface *obj = 0;
    int count = 0;
    Value *result = self->result;
    result->FUN_00983360();
    result->type = 0;
    if (self->count >= 1)
    {
        obj = (Interface *)((RefThingCtor *)self->FUN_00983430(0))->FUN_00983240((int)self->block);
        if (obj)
        {
            switch (obj->f2())
            {
            case 2:
            case 3:
            case 4:
            case 5: {
                Object *p = (Object *)FUN_0099AD70(obj);
                if (p)
                    p->unk8->retain(p);
                b = p;
                break;
            }
            default: {
                Object *p = (Object *)((char *)obj - 16);
                if (p)
                    p->unk8->retain(p);
                a = p;
                break;
            }
            }
        }
    }
    if (self->count >= 2)
        count = self->count - 1;
    Value value;
    value.type = 0;
    if (self->wrapper.object)
    {
        Block *block = self->block;
        int index = ((block->end - block->begin) >> 4) + block->count * 32 - 32;
        int storage[9];
        GASFnCall *call = new (storage) GASFnCall((int)&value, (int)obj, (int)block, count, index - 4);
        self->wrapper.FUN_00980CD0((int)call, 0);
        call->GASFnCall::~GASFnCall();
    }
    else
    {
        Object *target = self->object ? (Object *)((char *)self->object - 16) : 0;
        if (target)
            target->unk8->retain(target);
        Block *block = self->block;
        int index = ((block->end - block->begin) >> 4) + block->count * 32 - 32;
        {
            int storage[9];
            GASFnCall *call = new (storage) GASFnCall((int)&value, (int)obj, (int)block, count, index - 4);
            target->invoke(call, 0, 0);
            call->GASFnCall::~GASFnCall();
        }
        target->unk8->release(target, 0);
    }
    self->result->FUN_00983480(&value);
    if (value.type >= 5)
        value.FUN_00983360();
    if (b)
        b->unk8->release(b, 0);
    if (a)
        a->unk8->release(a, 0);
}
