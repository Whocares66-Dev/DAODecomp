#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxLinkFn.h"
#include <intrin.h>
#include <new>

namespace Stub { OC3Ent::Face::FxObject* ReturnZero(); }

namespace OC3Ent {
namespace Face {

FxLinkFn* FindLinkFunction(const FxName& name);

template<>
__forceinline FxArray<FxLinkFn*>::~FxArray()
{
    FxFree(data, capacity * sizeof(FxLinkFn*));
    data = 0;
    count = 0;
    capacity = 0;
}

typedef OC3Ent::Face::FxArray<FxLinkFn*> FxLinkFnArray;

extern FxLinkFnArray* DAT_00C4BD70;

template<class T>
__forceinline void FxSwapVal(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template<class T>
__forceinline void FxClearArray(OC3Ent::Face::FxArray<T>& arr)
{
    OC3Ent::Face::FxArray<T> empty;
    empty.data = 0;
    empty.capacity = 0;
    empty.count = 0;
    FxSwapVal(arr.data, empty.data);
    FxSwapVal(arr.capacity, empty.capacity);
    FxSwapVal(arr.count, empty.count);
}

template<class T> __forceinline void FxDestroy(T* p) { if (p) p->~T(); }

extern FxClass* DAT_00C4BDA4;
FxClass* CreateFxNamedObjectClass();

extern FxClass* DAT_00C4BD6C;
FxClass* CreateFxLinkFnClass();

template<> FxArray<FxLinkFn::Param>::~FxArray();

// FUNCTION: 0x00A10120
FxClass* CreateFxLinkFnClass()
{
    return new FxClass("FxLinkFn", 0,
        DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = CreateFxNamedObjectClass()),
        sizeof(FxLinkFn), Stub::ReturnZero);
}

// FUNCTION: 0x00A101B0
void __fastcall DestroyLinkFunctionName(FxName* name)
{
    name->~FxName();
}

// FUNCTION: 0x00A101C0
FxLinkFn* FindLinkFunction(const FxName& name)
{
    if (DAT_00C4BD70) {
        unsigned int count = DAT_00C4BD70->count;
        for (unsigned int i = 0; i < count; ++i) {
            FxName& current = DAT_00C4BD70->data[i]->name;
            if (current == name)
                return DAT_00C4BD70->data[i];
        }
    }
    return 0;
}

// FUNCTION: 0x00A10230
int GetLinkFunctionType(const FxName& name)
{
    FxLinkFn* function = FindLinkFunction(name);
    if (function)
        return function->vf20();
    return -1;
}

// FUNCTION: 0x00A10CA0
FxLinkFn::~FxLinkFn()
{
}

// FUNCTION: 0x00A10D20
FxClass* FxLinkFn::vf00()
{
    FxClass* type = DAT_00C4BD6C;
    if (!type)
        DAT_00C4BD6C = type = CreateFxLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10D40
void FxLinkFn::vf04()
{
    FxClass* type = DAT_00C4BD6C;
    if (!type)
        DAT_00C4BD6C = type = CreateFxLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A10D60
FxString& FxLinkFn::vf18(unsigned int index)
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

// FUNCTION: 0x00A12960
void FUN_00A12960()
{
    if (DAT_00C4BD70)
    {
        unsigned int num = DAT_00C4BD70->count;
        for (unsigned int i = 0; i < num; ++i)
        {
            FxLinkFn* obj = DAT_00C4BD70->data[i];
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

}
}
