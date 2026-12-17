#include <new>
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxArray.h"

namespace OC3Ent
{
namespace Face
{

static inline void FxConstructClassArray(FxArray<FxClass *> *where)
{
    new (where) FxArray<FxClass *>(0u);
}

static inline void DestroyClassArray(FxArray<FxClass *> *array)
{
    if (array)
        array->ReleaseStorage();
}

FxArray<FxClass *> *g_fxClassRegistry;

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
FxClass *FxClass::FindClassDesc(const FxName &name)
{
    if (g_fxClassRegistry)
    {
        unsigned int count = g_fxClassRegistry->count;
        for (unsigned int i = 0; i < count; ++i)
        {
            if (g_fxClassRegistry->data[i]->name == name)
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
    FxClass::FindClassDesc(className);
    if (base)
        ++base->numChildren;
    g_fxClassRegistry->PushBack(this);
}

// FUNCTION: 0x00A0DD00
void FxClass::Startup()
{
    if (!g_fxClassRegistry)
    {
        g_fxClassRegistry = static_cast<FxArray<FxClass *> *>(FxAlloc(sizeof(*g_fxClassRegistry)));
        FxConstructClassArray(g_fxClassRegistry);
        g_fxClassRegistry->Reserve(64);
    }
}

// FUNCTION: 0x00A0DD80
void FxClass::Shutdown()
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
        FxArrayStorage<FxClass *> old;
        old.Initialize(0);
        array->Swap(old);
        old.ReleaseStorage();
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
