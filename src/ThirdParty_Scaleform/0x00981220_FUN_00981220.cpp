#include <new>
#include "GASFnCall.h" // verified class header (tools/adopt.py)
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
