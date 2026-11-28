// Candidate for 0x00418CE0 FUN_00418CE0. Check: python tools/daocheck.py <this
// file>

#include "gfx/GMemory.h"
struct GMutex
{
    int pad[7];
    ~GMutex() throw();
};
struct GWaitCondition
{
    int pad[4];
    ~GWaitCondition() throw();
};

struct Waiter
{
    int value;
    GMutex mutex;
    GWaitCondition condition;
    void Run();
    void FUN_0099E960();
};

extern Waiter *volatile DAT_00C1D3E4;

// Stops the global Waiter: runs it, destroys its condition and mutex, frees it,
// and clears the global.
// From src/ThirdParty_Scaleform/0x00418CE0_FUN_00418CE0.cpp
// FUNCTION: 0x00418CE0
void FUN_00418CE0()
{
    void *volatile ptr;
    if (DAT_00C1D3E4 != 0)
    {
        DAT_00C1D3E4->Run();
        ptr = DAT_00C1D3E4;
        ptr = ptr;
        if (ptr != 0)
        {
            Waiter *w = (Waiter *)ptr;
            w->condition.~GWaitCondition();
            w->mutex.~GMutex();
            w->FUN_0099E960();
            GMemory::Free(w);
        }
        DAT_00C1D3E4 = 0;
    }
}

#include "GASEnvironment.h" // verified class header (tools/adopt.py)

struct RefObj
{
    int pad[3];
    int refs;
    void FUN_009802B0();
};
struct Log;
struct GASValue
{
    int *FUN_00983980(int *, GASEnvironment *, int) const;
    int FUN_00983120(Log *);
    unsigned FUN_00983CF0(void *);
};
struct RefThingCtor
{
    int FUN_00983240(int);
};
struct ScaleformValue
{
    int FUN_00983C00(int *);
};
struct FunctionCall
{
    int pad[6];
    GASEnvironment *env;
    int nargs;
};
char *__fastcall FUN_00983430(FunctionCall *, void *, unsigned);
typedef char *(__thiscall *ArgumentFn)(FunctionCall *, unsigned);
#define GetArgument(state, index) ((ArgumentFn)FUN_00983430)(state, index)
struct Dispatch
{
    void(__fastcall *acquire)(void *);
    void(__fastcall *release)(void *, int);
};
struct ObjectType
{
    virtual void f0();
    virtual void f1();
    virtual int GetType();
};
struct Obj
{
    int pad[2];
    Dispatch *dispatch;
    int padC;
    ObjectType type;
    int pad14[8];
    GASValue **names;
    int count;
};
struct MemberVisitor
{
    virtual ~MemberVisitor() throw()
    {
    }
    int unk4;
    int unk8;
    unsigned char unkC, unkD;
    MemberVisitor(int, int, unsigned char, unsigned char);
};
struct PropertyValue
{
    unsigned char type, flags;
    short pad;
    int data[3];
};
struct ObjectInterface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual bool Get(int, RefObj **, PropertyValue *);
    virtual void f8();
    virtual void SetFlags(int, RefObj **, unsigned char);
    virtual void Visit(int, MemberVisitor *, int);
};
Obj **__cdecl FUN_009B4FA0(Obj **, GASEnvironment *, int *, const char *, int);
extern const char DAT_00AE32F0[];
// Sets property flags on an object, optionally for a list of member names.
// From src/ThirdParty_Scaleform/0x009343E0_FUN_009343E0.cpp
// FUNCTION: 0x009343E0
void GAS_GlobalASSetPropFlags(FunctionCall &call)
{
    GASEnvironment *env = call.env;
    unsigned version = (unsigned char &)env->unk7c;
    ObjectInterface *__restrict target =
        (ObjectInterface *)((RefThingCtor *)GetArgument(&call, 0))->FUN_00983240((int)env);
    if (!target)
        return;
    GASValue *value = (GASValue *)GetArgument(&call, 1);
    Obj *names = 0;
    if (((Value *)value)->type == 5)
    {
        int s;
        Obj *temp;
        Obj **result = FUN_009B4FA0(&temp, call.env, value->FUN_00983980(&s, call.env, -1), DAT_00AE32F0, 0x3fffffff);
        if (*result)
            (*result)->dispatch->acquire(*result);
        names = *result;
        if (temp)
            temp->dispatch->release(temp, 0);
        RefObj *p = (RefObj *)s;
        if (--p->refs == 0)
            p->FUN_009802B0();
    }
    else if (((Value *)value)->type == 6)
    {
        Obj *obj = (Obj *)((GASValue *)GetArgument(&call, 1))->FUN_00983120((Log *)call.env);
        if (obj)
        {
            if (obj->type.GetType() == 7)
            {
                obj->dispatch->acquire(obj);
                names = obj;
            }
            else
            {
                if (obj->type.GetType() != 8)
                    return;
                int s;
                Obj *temp;
                Obj **result =
                    FUN_009B4FA0(&temp, call.env, value->FUN_00983980(&s, call.env, -1), DAT_00AE32F0, 0x3fffffff);
                if (*result)
                    (*result)->dispatch->acquire(*result);
                names = *result;
                if (temp)
                    temp->dispatch->release(temp, 0);
                RefObj *p = (RefObj *)s;
                if (--p->refs == 0)
                    p->FUN_009802B0();
            }
        }
    }
    else if (((Value *)value)->type != 1)
        return;
    unsigned char set = ((ScaleformValue *)GetArgument(&call, 2))->FUN_00983C00((int *)call.env) & 7;
    unsigned char clear =
        (call.nargs == 3 ? (version == 5 ? -1 : 0) : ((GASValue *)GetArgument(&call, 3))->FUN_00983CF0(call.env)) & 7;
    int context = (int)call.env + 0x78;
    union {
        int storage[4];
        PropertyValue value;
    } work;
    if (!names)
    {
        MemberVisitor *visitor = (MemberVisitor *)work.storage;
        visitor->MemberVisitor::MemberVisitor(context, (int)target, set, clear);
        target->Visit(context, visitor, 4);
        return;
    }
    Obj *current = (Obj *volatile &)names;
    int count = current->count;
    for (int i = 0; i < count; ++i, current = (Obj *volatile &)names)
    {
        GASValue *name = current->names[i];
        if (name)
        {
            RefObj *str;
            name->FUN_00983980((int *)&str, call.env, -1);
            PropertyValue &v = work.value;
            v.type = 0;
            v.flags = 0;
            if (target->Get(context, &str, &v))
                target->SetFlags(context, &str, (~clear & v.flags) | set);
            if (v.type >= 5)
                ((Value *)&v)->FUN_00983360();
            RefObj *p = str;
            if (--p->refs == 0)
                p->FUN_009802B0();
        }
    }
    current->dispatch->release(current, 0);
}

#undef GetArgument
