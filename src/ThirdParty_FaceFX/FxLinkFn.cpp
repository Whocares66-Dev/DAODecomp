#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxLinkFn.h"
#include <intrin.h>
#include <new>
#include "OC3Ent/Face/FxNullLinkFn.h"
#include "OC3Ent/Face/FxLinearLinkFn.h"
#include "OC3Ent/Face/FxQuadraticLinkFn.h"
#include "OC3Ent/Face/FxCubicLinkFn.h"
#include "OC3Ent/Face/FxSqrtLinkFn.h"
#include "OC3Ent/Face/FxNegateLinkFn.h"
#include "OC3Ent/Face/FxInverseLinkFn.h"
#include "OC3Ent/Face/FxOneClampLinkFn.h"
#include "OC3Ent/Face/FxConstantLinkFn.h"
#include "OC3Ent/Face/FxCorrectiveLinkFn.h"
#include "OC3Ent/Face/FxClampedLinearLinkFn.h"

// Keep the placement argument alive through allocation and construction.
struct LinkRegistryPlacement
{
    LinkRegistryPlacement()
    {
    }
};
__forceinline void *operator new(size_t, void *storage, LinkRegistryPlacement)
{
    return storage;
}
// The matching delete the unwind calls if construction throws: empty (folded into the shared no-op 0x005BDCF0).
inline void operator delete(void *, void *, LinkRegistryPlacement)
{
}

namespace Stub
{
OC3Ent::Face::FxObject *ReturnZero();
}

namespace OC3Ent
{
namespace Face
{

FxLinkFn *FindLinkFunction(const FxName &name);

template <> __forceinline FxArray<FxLinkFn *>::~FxArray()
{
    FxFree(data, capacity * sizeof(FxLinkFn *));
    data = 0;
    count = 0;
    capacity = 0;
}

typedef OC3Ent::Face::FxArray<FxLinkFn *> FxLinkFnArray;

FxLinkFnArray *g_fxLinkFnRegistry;

template <class T> __forceinline void FxSwapVal(T &a, T &b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T> __forceinline void FxClearArray(OC3Ent::Face::FxArray<T> &arr)
{
    OC3Ent::Face::FxArray<T> empty;
    empty.data = 0;
    empty.capacity = 0;
    empty.count = 0;
    FxSwapVal(arr.data, empty.data);
    FxSwapVal(arr.capacity, empty.capacity);
    FxSwapVal(arr.count, empty.count);
}

template <class T> __forceinline void FxDestroy(T *p)
{
    if (p)
        p->~T();
}

extern FxClass *g_fxNamedObjectClass;

FxClass *g_fxLinkFnClass;
FxClass *CreateFxLinkFnClass();

template <> __declspec(noalias) void FxArray<FxLinkFn *>::PushBack(FxLinkFn *const &);

extern FxClass *g_fxNullLinkFnClass;
extern FxClass *g_fxLinearLinkFnClass;
extern FxClass *g_fxQuadraticLinkFnClass;
extern FxClass *g_fxCubicLinkFnClass;
extern FxClass *g_fxSqrtLinkFnClass;
extern FxClass *g_fxNegateLinkFnClass;
extern FxClass *g_fxInverseLinkFnClass;
extern FxClass *g_fxOneClampLinkFnClass;
extern FxClass *g_fxConstantLinkFnClass;
extern FxClass *g_fxCorrectiveLinkFnClass;
extern FxClass *g_fxClampedLinearLinkFnClass;

FxClass *CreateFxLinkFnClass();
FxClass *CreateFxNullLinkFnClass();
FxClass *CreateFxLinearLinkFnClass();
FxClass *CreateFxQuadraticLinkFnClass();
FxClass *CreateFxCubicLinkFnClass();
FxClass *CreateFxSqrtLinkFnClass();
FxClass *CreateFxNegateLinkFnClass();
FxClass *CreateFxInverseLinkFnClass();
FxClass *CreateFxOneClampLinkFnClass();
FxClass *CreateFxConstantLinkFnClass();
FxClass *CreateFxCorrectiveLinkFnClass();
FxClass *CreateFxClampedLinearLinkFnClass();

static __forceinline void RegisterLinkFunction(FxLinkFn *p)
{
    if (p)
    {
        FindLinkFunction(p->name);
        g_fxLinkFnRegistry->PushBack(p);
    }
}

// FUNCTION: 0x00A10120
FxClass *CreateFxLinkFnClass()
{
    return new FxClass("FxLinkFn", 0,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxLinkFn), Stub::ReturnZero);
}

// FUNCTION: 0x00A101B0
void __fastcall DestroyLinkFunctionName(FxName *name)
{
    name->~FxName();
}

// FUNCTION: 0x00A101C0
FxLinkFn *FindLinkFunction(const FxName &name)
{
    if (g_fxLinkFnRegistry)
    {
        unsigned int count = g_fxLinkFnRegistry->count;
        for (unsigned int i = 0; i < count; ++i)
        {
            FxName &current = g_fxLinkFnRegistry->data[i]->name;
            if (current == name)
                return g_fxLinkFnRegistry->data[i];
        }
    }
    return 0;
}

// FUNCTION: 0x00A10230
int GetLinkFunctionType(const FxName &name)
{
    FxLinkFn *function = FindLinkFunction(name);
    if (function)
        return function->vf20();
    return -1;
}

// FUNCTION: 0x00A10CA0
FxLinkFn::~FxLinkFn()
{
}

// FUNCTION: 0x00A10D20
FxClass *FxLinkFn::vf00()
{
    FxClass *type = g_fxLinkFnClass;
    if (!type)
        g_fxLinkFnClass = type = CreateFxLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10D40
void FxLinkFn::vf04()
{
    FxClass *type = g_fxLinkFnClass;
    if (!type)
        g_fxLinkFnClass = type = CreateFxLinkFnClass();
    type->GetCurrentVersion();
}

// Slots 3 to 5: the exe shares these bodies with identical code (0x00455850 the one-argument no-op, 0x004F9390 the
// address of +8, 0x0086A210 the dword at +0x1C).
void FxLinkFn::Serialize(FxArchive &)
{
}

const FxString &FxLinkFn::vf10() const
{
    return unk8;
}

unsigned int FxLinkFn::vf14()
{
    return params.Length();
}

// FUNCTION: 0x00A10D60
FxString &FxLinkFn::vf18(unsigned int index)
{
    return params.data[index].name.GetAsString();
}

// FUNCTION: 0x00A10D80
float FxLinkFn::vf1C(unsigned int index)
{
    return params.data[index].value;
}

// FUNCTION: 0x00A11950
FxLinkFn::FxLinkFn() : unk20(0)
{
}

// FUNCTION: 0x00A119B0 OC3Ent::Face::FxLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A12450
void FUN_00A12450()
{
    if (!g_fxLinkFnRegistry)
    {
        if (!g_fxLinkFnClass)
            g_fxLinkFnClass = CreateFxLinkFnClass();
        g_fxLinkFnRegistry = static_cast<FxLinkFnArray *>(FxAlloc(sizeof(FxLinkFnArray)));
        new (g_fxLinkFnRegistry, LinkRegistryPlacement()) FxArray<FxLinkFn *>(0u);
        g_fxLinkFnRegistry->Reserve(12);

        if (!g_fxNullLinkFnClass)
            g_fxNullLinkFnClass = CreateFxNullLinkFnClass();
        if (!g_fxLinearLinkFnClass)
            g_fxLinearLinkFnClass = CreateFxLinearLinkFnClass();
        RegisterLinkFunction(new FxLinearLinkFn());
        if (!g_fxQuadraticLinkFnClass)
            g_fxQuadraticLinkFnClass = CreateFxQuadraticLinkFnClass();
        RegisterLinkFunction(new FxQuadraticLinkFn());
        if (!g_fxCubicLinkFnClass)
            g_fxCubicLinkFnClass = CreateFxCubicLinkFnClass();
        RegisterLinkFunction(new FxCubicLinkFn());
        if (!g_fxSqrtLinkFnClass)
            g_fxSqrtLinkFnClass = CreateFxSqrtLinkFnClass();
        RegisterLinkFunction(new FxSqrtLinkFn());
        if (!g_fxNegateLinkFnClass)
            g_fxNegateLinkFnClass = CreateFxNegateLinkFnClass();
        RegisterLinkFunction(new FxNegateLinkFn());
        if (!g_fxInverseLinkFnClass)
            g_fxInverseLinkFnClass = CreateFxInverseLinkFnClass();
        RegisterLinkFunction(new FxInverseLinkFn());
        if (!g_fxOneClampLinkFnClass)
            g_fxOneClampLinkFnClass = CreateFxOneClampLinkFnClass();
        RegisterLinkFunction(new FxOneClampLinkFn());
        if (!g_fxConstantLinkFnClass)
            g_fxConstantLinkFnClass = CreateFxConstantLinkFnClass();
        RegisterLinkFunction(new FxConstantLinkFn());
        if (!g_fxCorrectiveLinkFnClass)
            g_fxCorrectiveLinkFnClass = CreateFxCorrectiveLinkFnClass();
        RegisterLinkFunction(new FxCorrectiveLinkFn());
        RegisterLinkFunction(new FxNullLinkFn("custom"));
        RegisterLinkFunction(new FxNullLinkFn("perlin noise"));
        if (!g_fxClampedLinearLinkFnClass)
            g_fxClampedLinearLinkFnClass = CreateFxClampedLinearLinkFnClass();
        RegisterLinkFunction(new FxClampedLinearLinkFn());
    }
}

// FUNCTION: 0x00A12960
void FUN_00A12960()
{
    if (g_fxLinkFnRegistry)
    {
        unsigned int num = g_fxLinkFnRegistry->count;
        for (unsigned int i = 0; i < num; ++i)
        {
            FxLinkFn *obj = g_fxLinkFnRegistry->data[i];
            if (obj)
            {
                delete obj;
            }
        }
        FxClearArray(*g_fxLinkFnRegistry);
        FxDestroy(g_fxLinkFnRegistry);
        OC3Ent::Face::FxFree(g_fxLinkFnRegistry, sizeof(FxLinkFnArray));
        g_fxLinkFnRegistry = 0;
    }
}

} // namespace Face
} // namespace OC3Ent
