#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GFxMeshSet.h"         // verified class header (tools/adopt.py)

class FreeListOwner;
struct RefObj
{
    void *unk0;
    FreeListOwner *unk4;
    RefObj *unk8;
    int unkC;
    unsigned unk10;
    unsigned unk14;
    void FUN_009802B0();
};

struct Entry
{
    int value;
    RefObj *obj;
};

struct ArrayData
{
    Entry *data;
    unsigned size;
    unsigned capacity;
    Entry initial;
    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned mode = capacity >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
            {
                if (requested < (capacity & 0x3fffffff))
                    return;
            }
            if (mode & 1)
                return;
        }
        static_cast<volatile unsigned &>(capacity) = capacity & 0xc0000000;
        Entry *ptr = static_cast<Entry *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
    void FUN_00934CD0(unsigned);
    void FUN_00933B10(unsigned);
};

#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009B8FB0(GASFunctionRef *, GASGlobalContext *);

struct GASStringNode
{
    int unk0[3];
    int refs;
    unsigned hash;
};
struct GASString
{
    GASStringNode *node;
};

struct RefObject;
struct RefOps
{
    void(__thiscall *addRef)(RefObject *);
    void(__fastcall *release)(RefObject *, int);
};
struct RefObject
{
    int unk0[2];
    RefOps *ops;
};

typedef GASFunctionRef *(*Factory)(GASFunctionRef *, GASGlobalContext *);
struct Binding
{
    Factory create;
    RefObject *owner;
};
struct Pair
{
    const GASString *key;
    const Binding *binding;
};
union Local {
    Pair pair;
    unsigned int valueStorage[sizeof(GASValue) / sizeof(unsigned int)];
};

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface
{
};
struct FactoryTable
{
    void FUN_00927C90(const Pair &, unsigned);
};

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009B3880(GASFunctionRef *, GASGlobalContext *);

struct FactoryLocalValue
{
    unsigned char type;
    GASStringNode *node;
    int unk8, unkC;
};
union FactoryValueLocal {
    Pair pair;
    FactoryLocalValue value;
};

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009B5AB0(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009B9870(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009B9CE0(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BABA0(GASFunctionRef *, GASGlobalContext *);

struct GlobalContextMethods : GASGlobalContext
{
    void FUN_0093B0A0(GASStringContext *, GASObject *);
};

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_00972340(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BC050(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BD150(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BE0C0(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BF360(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009A4D40(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C0A90(GASFunctionRef *, GASGlobalContext *);

struct GASGlobalContextImpl : GASGlobalContext
{
    void FUN_0093B500(GASStringContext *, GASObject *);
};

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_00929F30(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009A3FA0(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C36A0(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C49B0(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C6570(GASFunctionRef *, GASGlobalContext *);

void __fastcall FUN_00927C90(M278 *, unsigned, const Pair &, unsigned);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C7C90(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C95B0(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009CA9B0(GASFunctionRef *, GASGlobalContext *);

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009CBBF0(GASFunctionRef *, GASGlobalContext *);

struct ScaleformSettings00947160
{
    int data[0x13];
    unsigned char flag;
};
struct ScaleformValue
{
    void FUN_009D5810(float);
};
struct FUN_009D0C90
{
    void Dispose();
};
struct PointArray
{
};
struct Object
{
};
struct Source
{
};
struct ScaleformState
{
    char pad[0x168];
    Source source;
    int unk16c;
    void FUN_009D43F0();
    void FUN_009D4D50();
    float *FUN_009D4EB0(float *, const float *);
};
void __fastcall FUN_009D3710(GFxMeshSet *, void *, Source *);
struct Obj
{
    char pad[4];
    float bounds[4];
    char pad14[0x18];
    unsigned char flags;
    void FUN_009489C0(GFxMeshSet *, PointArray *, int *, ScaleformState *);
    void FUN_0094A480(GFxMeshSet *, float, int *, ScaleformState *, float);
};
struct ScaleformObject
{
    int pad[8];
    unsigned char state;
    void FUN_00947220(Obj *);
    void FUN_00946A30();
    void FUN_009475D0();
    void FUN_0094A210(Object *);
};
ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *);
void __fastcall FUN_009D0B40(ScaleformState *, void *, float *, float);
void __fastcall FUN_009D5830(void *);
// Builds and processes the object's mesh using the supplied state.
// From src/ThirdParty_Scaleform/0x0094A480_FUN_0094A480.cpp
// FUNCTION: 0x0094A480
void Obj::FUN_0094A480(GFxMeshSet *mesh, float value, int *param, ScaleformState *state, float margin)
{
    struct Locals
    {
        ScaleformSettings00947160 settings;
        float bounds[4];
        ScaleformObject iter;
        int rest[0x14];
    } v;
    FUN_00947160(&v.settings);
    ((ScaleformValue *)&v.settings)->FUN_009D5810(value);
    v.settings.flag = (flags >> 3) & 1;
    if (flags & 0x10)
        ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(mesh, bounds, margin);
    if (state)
    {
        state->FUN_009D43F0();
        if (flags & 0x10)
            ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(
                mesh, state->FUN_009D4EB0(v.bounds, bounds), margin);
    }
    v.iter.FUN_00947220(this);
    while (v.iter.state != 1)
    {
        if (v.iter.state == 2)
        {
            FUN_009489C0(mesh, (PointArray *)&v.settings, param, state);
            FUN_009D5830(&v.settings);
            if (v.iter.state == 1)
                break;
            if (v.iter.state == 2)
                v.iter.FUN_00946A30();
            else
                v.iter.FUN_009475D0();
        }
        else
            v.iter.FUN_0094A210((Object *)&v.settings);
    }
    FUN_009489C0(mesh, (PointArray *)&v.settings, param, state);
    if (state && state->unk16c)
    {
        state->FUN_009D4D50();
        ((void(__thiscall *)(GFxMeshSet *, Source *))FUN_009D3710)(mesh, &state->source);
    }
    ((FUN_009D0C90 *)((char *)&v.settings + 0x1c))->Dispose();
    ((FUN_009D0C90 *)((char *)&v.settings + 8))->Dispose();
}
