#include <new>
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxArray.h"

namespace
{
// A constructed placement argument preserves the registry initialization unwind
// frame.
struct ClassRegistryPlacement
{
    ClassRegistryPlacement()
    {
    }
};
} // namespace

__forceinline void *operator new(size_t, void *storage, ClassRegistryPlacement)
{
    return storage;
}
// The matching delete the unwind calls if construction throws: empty (folded into the shared no-op 0x005BDCF0).
inline void operator delete(void *, void *, ClassRegistryPlacement)
{
}

namespace OC3Ent
{
namespace Face
{

static __forceinline void DestroyClassArray(FxArray<FxClass *> *array)
{
    if (array)
    {
        FxClass **data = array->data;
        unsigned int capacity = array->capacity;
        FxFree(data, capacity * sizeof(*data));
        array->data = 0;
        array->count = 0;
        array->capacity = 0;
    }
}

FxArray<FxClass *> *DAT_00C4BD60;

static __forceinline bool SameClassName(FxName &a, const FxName &b)
{
    if (a.entry)
        return *a.entry == *b.entry;
    a.entry = FxName::NullName.entry;
    return *a.entry == *b.entry;
}

// FUNCTION: 0x00A0DB80
unsigned short FxClass::GetCurrentVersion() const
{
    return version;
}

// FUNCTION: 0x00A0DB90
FxObject *FxClass::FUN_00A0DB90() const
{
    if (constructObject)
        return constructObject();
    return 0;
}

// FUNCTION: 0x00A0DBA0
bool FxClass::FUN_00A0DBA0(const FxClass *ancestor) const
{
    const FxClass *type = this;
    while (type)
    {
        if (type == ancestor)
            return true;
        type = type->base;
    }
    return false;
}

// FUNCTION: 0x00A0DBC0
FxClass *FUN_00A0DBC0(const FxName &name)
{
    if (DAT_00C4BD60)
    {
        unsigned int count = DAT_00C4BD60->count;
        for (unsigned int i = 0; i < count; ++i)
        {
            if (SameClassName(DAT_00C4BD60->data[i]->name, name))
                return DAT_00C4BD60->data[i];
        }
    }
    return 0;
}

// FUNCTION: 0x00A0DC30
bool FxClass::IsSameType(const FxClass *other) const
{
    return this == other;
}

// FUNCTION: 0x00A0DC40
FxClass::FxClass(const char *className, unsigned short classVersion, FxClass *parent, unsigned int objectSize,
                 FxObject *(*construct)())
    : name(className), version(classVersion), base(parent), numChildren(0), size(objectSize), constructObject(construct)
{
    FUN_00A0DBC0(className);
    if (base)
        ++base->numChildren;
    DAT_00C4BD60->PushBack(this);
}

// FUNCTION: 0x00A0DD00
void FUN_00A0DD00()
{
    if (!DAT_00C4BD60)
    {
        DAT_00C4BD60 = static_cast<FxArray<FxClass *> *>(FxAlloc(sizeof(*DAT_00C4BD60)));
        new (DAT_00C4BD60, ClassRegistryPlacement()) FxArray<FxClass *>(0);
        DAT_00C4BD60->Reserve(64);
    }
}

// FUNCTION: 0x00A0DD80
void FUN_00A0DD80()
{
    if (DAT_00C4BD60)
    {
        unsigned int count = DAT_00C4BD60->count;
        for (unsigned int i = 0; i < count; ++i)
        {
            FxClass **slot = &DAT_00C4BD60->data[i];
            if (*slot)
                (*slot)->~FxClass();
            FxFree(*slot, sizeof(FxClass));
            *slot = 0;
        }
        FxArray<FxClass *> *array = DAT_00C4BD60;
        FxClass **data = (FxClass * *volatile &)array->data;
        (FxClass * *volatile &)array->data = 0;
        unsigned int capacity = (volatile unsigned int &)array->capacity;
        array->capacity = 0;
        (volatile unsigned int &)array->count = 0;
        FxFree(data, capacity * sizeof(*data));
        DestroyClassArray(DAT_00C4BD60);
        FxFree(DAT_00C4BD60, sizeof(*DAT_00C4BD60));
        DAT_00C4BD60 = 0;
    }
}

} // namespace Face
} // namespace OC3Ent
