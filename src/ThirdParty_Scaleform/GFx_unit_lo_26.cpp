#include <math.h>
#include "GFxMeshSet.h" // verified class header (tools/adopt.py)

template <class T> struct GPoint
{
    T x, y;
    GPoint(T a, T b) : x(a), y(b)
    {
    }
    GPoint()
    {
    }
};
struct GMatrix2D
{
    float M[2][3];
    void SetIdentity();
    void Transform(GPoint<float> *, const GPoint<float> &) const;
};
struct Entry
{
    char data[40];
    void FUN_009D0350(void *, void *, float, int);
};
struct Arg;
struct Runs;
struct PointArray
{
    void FUN_009D59B0(float);
    void FUN_009D5860(float *, float *, float *, float *);
};
struct ScaleformState
{
    char pad[100];
    char unk64;
    void FUN_009D5140(Runs *, Entry *, unsigned);
};
void __fastcall FUN_009D3840(GFxMeshSet *, void *, const void *);
void __fastcall FUN_009D3B10(GFxMeshSet *, void *, PointArray *, Entry *, unsigned, void *, int);
struct Result
{
    int data[84];
    void FUN_009D5230(ScaleformState *, float *, float, int);
};
struct Obj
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
    virtual Entry *f10(unsigned *);
    char pad[0x28];
    unsigned char flags;
    int FUN_009461D0(PointArray *);
    void FUN_009489C0(GFxMeshSet *, PointArray *, int *, ScaleformState *);
};
void FUN_00945FA0(PointArray *, ScaleformState *);
void __fastcall FUN_009D5860(PointArray *, void *, float *, float *, float *, float *);
// Processes mesh entries and appends a transformed result when needed.
// From src/ThirdParty_Scaleform/0x009489C0_FUN_009489C0.cpp
// FUNCTION: 0x009489C0
void Obj::FUN_009489C0(GFxMeshSet *mesh, PointArray *points, int *param, ScaleformState *state)
{
    struct Locals
    {
        unsigned count;
        GPoint<float> out;
        float bounds[4];
        GMatrix2D m;
        struct
        {
            int unk;
            GMatrix2D matrix;
            int tail[2];
        } transform;
        Result result;
    } v;
    v.transform.matrix.SetIdentity();
    v.count = 0;
    Entry *entries = 0;
    if (flags & 0x40)
        entries = f10(&v.count);
    if (flags & 0xc0)
    {
        if (!state)
            goto ordinary;
        if (state->unk64)
        {
            int index = FUN_009461D0(points);
            if (index >= 0)
            {
                entries[index].FUN_009D0350(&v.transform, param, 1.0f, 0);

                v.m.M[0][0] = v.transform.matrix.M[0][0];
                v.m.M[0][1] = v.transform.matrix.M[0][1];
                v.m.M[1][0] = v.transform.matrix.M[1][0];
                v.m.M[1][1] = v.transform.matrix.M[1][1];
                v.m.M[1][2] = v.m.M[0][2] = 0;

                v.m.Transform(&v.out, GPoint<float>(1.0f, 0.0f));
                if (!(fabs(v.out.x) > 0.000001f && fabs(v.out.y) > 0.000001f))
                {

                    points->FUN_009D5860(&v.bounds[0], &v.bounds[1], &v.bounds[2], &v.bounds[3]);

                    v.result.FUN_009D5230(state, v.bounds, mesh->unkC, index);
                    ((void(__thiscall *)(GFxMeshSet *, const void *))FUN_009D3840)(mesh, &v.result);
                    return;
                }
            }
        }
    }
    if (state)
    {
        state->FUN_009D5140((Runs *)points, entries, v.count);
        FUN_00945FA0(points, state);
    }
ordinary:
    points->FUN_009D59B0((float)(mesh->unk8 * 0.25));
    ((void(__thiscall *)(GFxMeshSet *, PointArray *, Entry *, unsigned, void *, int))FUN_009D3B10)(
        mesh, points, entries, v.count, param, *param);
}

#include "GFxLogBase.h" // verified class header (tools/adopt.py)

namespace CallDeclarations
{
#include "GASFnCall.h" // verified class header (tools/adopt.py)
}
namespace EnvironmentDeclarations
{
#include "GASEnvironment.h" // verified class header (tools/adopt.py)
}
inline CallDeclarations::GASFnCall::~GASFnCall()
{
    unk0C.FUN_00980BF0();
}
struct RefCount
{
    int unk0, unk4, unk8;
    int count;
    void FUN_009802B0();
    __forceinline int GetCount() const
    {
        return count;
    }
};

struct GFxASCharacter;

struct State
{
    void *function;
    void *frame;
    unsigned flags;
    void FUN_00980BF0() throw();
    void FUN_00980CD0(const CallDeclarations::GASFnCall &, int);
};

struct GASValue
{
    unsigned char type;
    int unk4, unk8, unkC;
    GASValue *FUN_00982C00(GFxASCharacter *);
    State *FUN_00983020(State *, unsigned);
    void FUN_00983360();
    __forceinline void Release()
    {
        if (type >= 5)
            FUN_00983360();
    }
};

struct Context
{
    GASValue *top;
    GASValue *begin;
    GASValue *end;
    GASValue *previous;
    void *blocks;
    unsigned pageCount;
    void FUN_00926290();
    __forceinline int GetTopIndex() const
    {
        return (top - begin) + pageCount * 32 - 32;
    }
};

struct Table
{
    int pad0[4];
    RefCount *entries[0x50];
};
// Methods absent from the verified environment declaration.
struct EnvironmentOperations
{
    void FUN_00926F20(const GASValue &);
    void FUN_00936EF0(const int &);
};

struct Lookup
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual bool f34(Table *&, RefCount *const &, GASValue &);
};

struct GFxASCharacter
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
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
    virtual void f48();
    virtual void f4C();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual EnvironmentDeclarations::GASEnvironment *f5C();
    char pad04[0x68];
    Lookup lookup;
    void FUN_0097E910(int, GFxASCharacter *, int);
};

// Dispatches a focus event with the other character or a null value on the
// action stack.
// From src/ThirdParty_Scaleform/0x0097E910_FUN_0097E910.cpp
// FUNCTION: 0x0097E910
void GFxASCharacter::FUN_0097E910(int event, GFxASCharacter *other, int)
{
    struct Locals
    {
        RefCount *name;
        State handler;
        GASValue member;
        GASValue result;
        GASValue receiver;
        struct
        {
            int result, receiver, frame, state0, state1, state2, env, count, index;
        } callStorage;
    } locals;
    locals.member.type = 0;
    EnvironmentDeclarations::GASEnvironment *env = f5C();
    if (env)
    {
        int id = event == 1 ? 0x4e : 0x4f;
        locals.name = reinterpret_cast<Table *&>(env->unk78)->entries[id];
        ++locals.name->count;
        if (lookup.f34(reinterpret_cast<Table *&>(env->unk78), locals.name, locals.member))
        {
            locals.member.FUN_00983020(&locals.handler, 0);
            if (locals.handler.function)
            {
                if (other)
                {
                    reinterpret_cast<EnvironmentOperations *>(env)->FUN_00926F20(*locals.receiver.FUN_00982C00(other));
                    locals.receiver.Release();
                }
                else
                {
                    const int nullType = 1;
                    reinterpret_cast<EnvironmentOperations *>(env)->FUN_00936EF0(nullType);
                }
                Context *stack = reinterpret_cast<Context *>(reinterpret_cast<char *>(env) + 8);
                int index = stack->GetTopIndex();
                locals.result.type = 0;
                CallDeclarations::GASFnCall *call =
                    reinterpret_cast<CallDeclarations::GASFnCall *>(&locals.callStorage);
                locals.handler.FUN_00980CD0(call->GASFnCall::GASFnCall(reinterpret_cast<int>(&locals.result),
                                                                       reinterpret_cast<CallDeclarations::GASValue *>(
                                                                           locals.receiver.FUN_00982C00(this)),
                                                                       reinterpret_cast<unsigned>(env), 1, index),
                                            0);
                call->GASFnCall::~GASFnCall();
                locals.receiver.Release();
                stack->top->Release();
                --stack->top;
                if (stack->top < stack->begin)
                    stack->FUN_00926290();
                locals.result.Release();
            }
            locals.handler.FUN_00980BF0();
        }
        RefCount *ref = locals.name;
        --ref->count;
        if (ref->GetCount() == 0)
            ref->FUN_009802B0();
        locals.member.Release();
        return;
    }
    locals.member.Release();
}

struct Object
{
    int pad[12];
    int unk30;
};
class FUN_00980F10Class
{
  public:
    Object *object;
    bool FUN_00980D10();
    int FUN_00980F10(int value);
};
// Tests whether the object is present or has the requested value.
// From src/ThirdParty_Scaleform/0x00980F10_FUN_00980F10.cpp
// FUNCTION: 0x00980F10
int FUN_00980F10Class::FUN_00980F10(int value)
{
    if (!value)
        return object != 0;
    if (FUN_00980D10() && object->unk30 == value)
        return 1;
    return 0;
}
