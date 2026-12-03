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

FxArray<FxClass *> *g_fxClassRegistry;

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
FxObject *FxClass::ConstructObject() const
{
    if (constructObject)
        return constructObject();
    return 0;
}

// FUNCTION: 0x00A0DBA0
bool FxClass::IsKindOf(const FxClass *ancestor) const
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
    if (g_fxClassRegistry)
    {
        unsigned int count = g_fxClassRegistry->count;
        for (unsigned int i = 0; i < count; ++i)
        {
            if (SameClassName(g_fxClassRegistry->data[i]->name, name))
                return g_fxClassRegistry->data[i];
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
    g_fxClassRegistry->PushBack(this);
}

// FUNCTION: 0x00A0DD00
void FUN_00A0DD00()
{
    if (!g_fxClassRegistry)
    {
        g_fxClassRegistry = static_cast<FxArray<FxClass *> *>(FxAlloc(sizeof(*g_fxClassRegistry)));
        new (g_fxClassRegistry, ClassRegistryPlacement()) FxArray<FxClass *>(0);
        g_fxClassRegistry->Reserve(64);
    }
}

// FUNCTION: 0x00A0DD80
void FUN_00A0DD80()
{
    if (g_fxClassRegistry)
    {
        unsigned int count = g_fxClassRegistry->count;
        for (unsigned int i = 0; i < count; ++i)
        {
            FxClass **slot = &g_fxClassRegistry->data[i];
            if (*slot)
                (*slot)->~FxClass();
            FxFree(*slot, sizeof(FxClass));
            *slot = 0;
        }
        FxArray<FxClass *> *array = g_fxClassRegistry;
        FxClass **data = (FxClass * *volatile &)array->data;
        (FxClass * *volatile &)array->data = 0;
        unsigned int capacity = (volatile unsigned int &)array->capacity;
        array->capacity = 0;
        (volatile unsigned int &)array->count = 0;
        FxFree(data, capacity * sizeof(*data));
        DestroyClassArray(g_fxClassRegistry);
        FxFree(g_fxClassRegistry, sizeof(*g_fxClassRegistry));
        g_fxClassRegistry = 0;
    }
}

// Folded with Stub::ReturnThis at 0x0079AF30.
const FxName &FxClass::GetName() const
{
    return name;
}

// Folded with Stub::GetDword_0x10 at 0x0041F050.
unsigned int FxClass::GetSize() const
{
    return size;
}

} // namespace Face
} // namespace OC3Ent
