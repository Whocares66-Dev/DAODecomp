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

FxLinkFnArray *DAT_00C4BD70;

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

extern FxClass *DAT_00C4BDA4;
FxClass *CreateFxNamedObjectClass();

FxClass *DAT_00C4BD6C;
FxClass *CreateFxLinkFnClass();

template <> __declspec(noalias) void FxArray<FxLinkFn *>::PushBack(FxLinkFn *const &);

extern FxClass *DAT_00C4BD74;
extern FxClass *DAT_00C4BD78;
extern FxClass *DAT_00C4BD7C;
extern FxClass *DAT_00C4BD80;
extern FxClass *DAT_00C4BD84;
extern FxClass *DAT_00C4BD88;
extern FxClass *DAT_00C4BD8C;
extern FxClass *DAT_00C4BD90;
extern FxClass *DAT_00C4BD94;
extern FxClass *DAT_00C4BD98;
extern FxClass *DAT_00C4BD9C;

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
        DAT_00C4BD70->PushBack(p);
    }
}

// FUNCTION: 0x00A10120
FxClass *CreateFxLinkFnClass()
{
    return new FxClass("FxLinkFn", 0, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = CreateFxNamedObjectClass()),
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
    if (DAT_00C4BD70)
    {
        unsigned int count = DAT_00C4BD70->count;
        for (unsigned int i = 0; i < count; ++i)
        {
            FxName &current = DAT_00C4BD70->data[i]->name;
            if (current == name)
                return DAT_00C4BD70->data[i];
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
    FxClass *type = DAT_00C4BD6C;
    if (!type)
        DAT_00C4BD6C = type = CreateFxLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10D40
void FxLinkFn::vf04()
{
    FxClass *type = DAT_00C4BD6C;
    if (!type)
        DAT_00C4BD6C = type = CreateFxLinkFnClass();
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
    if (!DAT_00C4BD70)
    {
        if (!DAT_00C4BD6C)
            DAT_00C4BD6C = CreateFxLinkFnClass();
        DAT_00C4BD70 = static_cast<FxLinkFnArray *>(FxAlloc(sizeof(FxLinkFnArray)));
        new (DAT_00C4BD70, LinkRegistryPlacement()) FxArray<FxLinkFn *>(0u);
        DAT_00C4BD70->Reserve(12);

        if (!DAT_00C4BD74)
            DAT_00C4BD74 = CreateFxNullLinkFnClass();
        if (!DAT_00C4BD78)
            DAT_00C4BD78 = CreateFxLinearLinkFnClass();
        RegisterLinkFunction(new FxLinearLinkFn());
        if (!DAT_00C4BD7C)
            DAT_00C4BD7C = CreateFxQuadraticLinkFnClass();
        RegisterLinkFunction(new FxQuadraticLinkFn());
        if (!DAT_00C4BD80)
            DAT_00C4BD80 = CreateFxCubicLinkFnClass();
        RegisterLinkFunction(new FxCubicLinkFn());
        if (!DAT_00C4BD84)
            DAT_00C4BD84 = CreateFxSqrtLinkFnClass();
        RegisterLinkFunction(new FxSqrtLinkFn());
        if (!DAT_00C4BD88)
            DAT_00C4BD88 = CreateFxNegateLinkFnClass();
        RegisterLinkFunction(new FxNegateLinkFn());
        if (!DAT_00C4BD8C)
            DAT_00C4BD8C = CreateFxInverseLinkFnClass();
        RegisterLinkFunction(new FxInverseLinkFn());
        if (!DAT_00C4BD90)
            DAT_00C4BD90 = CreateFxOneClampLinkFnClass();
        RegisterLinkFunction(new FxOneClampLinkFn());
        if (!DAT_00C4BD94)
            DAT_00C4BD94 = CreateFxConstantLinkFnClass();
        RegisterLinkFunction(new FxConstantLinkFn());
        if (!DAT_00C4BD98)
            DAT_00C4BD98 = CreateFxCorrectiveLinkFnClass();
        RegisterLinkFunction(new FxCorrectiveLinkFn());
        RegisterLinkFunction(new FxNullLinkFn("custom"));
        RegisterLinkFunction(new FxNullLinkFn("perlin noise"));
        if (!DAT_00C4BD9C)
            DAT_00C4BD9C = CreateFxClampedLinearLinkFnClass();
        RegisterLinkFunction(new FxClampedLinearLinkFn());
    }
}

// FUNCTION: 0x00A12960
void FUN_00A12960()
{
    if (DAT_00C4BD70)
    {
        unsigned int num = DAT_00C4BD70->count;
        for (unsigned int i = 0; i < num; ++i)
        {
            FxLinkFn *obj = DAT_00C4BD70->data[i];
            if (obj)
            {
                delete obj;
            }
        }
        FxClearArray(*DAT_00C4BD70);
        FxDestroy(DAT_00C4BD70);
        OC3Ent::Face::FxFree(DAT_00C4BD70, sizeof(FxLinkFnArray));
        DAT_00C4BD70 = 0;
    }
}

} // namespace Face
} // namespace OC3Ent
