#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"
#include <new>

void ConstructAtFxString(OC3Ent::Face::FxString *storage, const OC3Ent::Face::FxString &source);

namespace OC3Ent
{
namespace Face
{

template <> __forceinline FxArray<FxString>::FxArray(unsigned int length) : FxArrayStorage<FxString>(length)
{
}

template <> __forceinline FxArray<FxString>::~FxArray()
{
}

extern FxClass *g_fxNamedObjectClass;
FxObject *FUN_00A13C70();

FxClass *g_fxFaceGraphNodeUserPropertyClass;

template <> __forceinline FxArrayBase<FxString>::FxArrayBase(unsigned n)
{
    if (n == 0)
        data = 0;
    else
        data = static_cast<FxString *>(FxAlloc(n * sizeof(FxString)));
    size = n;
    length = 0;
}

template <> __forceinline FxArrayBase<FxString>::~FxArrayBase()
{
    FxArray<FxString>::DestroyRange(data, data + length);
    FxFree(data, size * sizeof(FxString));
    data = 0;
    length = 0;
    size = 0;
}

// FUNCTION: 0x00A132F0
void FxFaceGraphNodeUserProperty::SetIntegerProperty(unsigned int value)
{
    if (propertyType == 0)
        integerProperty = value;
}

} // namespace Face
} // namespace OC3Ent

// FUNCTION: 0x00A13300
void ConstructAtFxString(OC3Ent::Face::FxString *storage, const OC3Ent::Face::FxString &source)
{
    new (&storage->buf) OC3Ent::Face::FxArrayBase<char>(source.buf);
}

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A13350
void FxFaceGraphNodeUserProperty::SetStringProperty(const FxString &value)
{
    if (propertyType == 3)
    {
        FxString *destination = strings.data;
        // Transfer the copied buffer to the property before releasing its old
        // buffer.
        unsigned int storage[sizeof(FxArrayBase<char>) / sizeof(unsigned int)];
        FxArrayBase<char> *replacement = reinterpret_cast<FxArrayBase<char> *>(storage);
        replacement->FxArrayBase<char>::FxArrayBase(value.buf);
        char *oldData = static_cast<char *volatile &>(destination->buf.data);
        char *data = static_cast<char *volatile &>(replacement->data);
        unsigned int capacity = static_cast<volatile unsigned &>(replacement->size);
        destination->buf.data = data;
        unsigned int oldCapacity = destination->buf.size;
        destination->buf.size = capacity;
        destination->buf.length = static_cast<volatile unsigned &>(replacement->length);
        FxFree(oldData, oldCapacity);
    }
}

// FUNCTION: 0x00A133A0
template <> void FxArray<FxString>::DestroyRange(FxString *first, FxString *last)
{
    for (; first != last; first++)
    {
        if (first != 0)
        {
            first->FxString::~FxString();
        }
    }
}

// FUNCTION: 0x00A133E0
template <> FxArray<FxString>::FxArray(const FxArray &other) : FxArrayStorage<FxString>(&other)
{
    while (count < other.count)
    {
        const FxString *source = other.data + count;
        FxString *destination = data + count;
        ::new (destination) FxString(*source);
        ++count;
    }
}

static inline void SwapFxStringPtr(FxString *&a, FxString *&b)
{
    FxString *tmp = a;
    a = b;
    b = tmp;
}

static inline void SwapPropUint(unsigned int &a, unsigned int &b)
{
    unsigned int tmp = a;
    a = b;
    b = tmp;
}

// FUNCTION: 0x00A134E0
template <> void FxArray<FxString>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArrayBase<FxString> temp(n);
        while (temp.length < count)
        {
            const FxString &source = data[temp.length];
            FxString *destination = temp.data + temp.length;
            new (destination) FxString(source);
            ++temp.length;
        }
        SwapFxStringPtr(data, temp.data);
        SwapPropUint(capacity, temp.size);
        SwapPropUint(count, temp.length);
    }
}

// FUNCTION: 0x00A13630
template <> void FxArray<FxString>::PushBack(const FxString &value)
{
    if (count >= capacity)
    {
        unsigned int n = capacity == 0 ? 1 : capacity * 2;
        FxArray<FxString> replacement(n);
        while (replacement.count < count)
        {
            const FxString *source = data + replacement.count;
            FxString *destination = replacement.data + replacement.count;
            new (destination) FxString(*source);
            ++replacement.count;
        }
        ::ConstructAtFxString(replacement.data + replacement.count, value);
        ++replacement.count;
        SwapFxStringPtr(data, replacement.data);
        SwapPropUint(capacity, replacement.capacity);
        SwapPropUint(count, replacement.count);
    }
    else
    {
        ::ConstructAtFxString(data + count, value);
        ++count;
    }
}

// FUNCTION: 0x00A137D0
template <> FxArchive &FxArray<FxString>::Serialize(FxArchive &archive)
{
    FxArchive *ar = &archive;
    if (ar->GetArchiveVersion() < 0x6a4 && ar->IsLoading())
    {
        unsigned short version = 0;
        ar->operator<<(version);
    }

    unsigned int length = count;
    ar->operator<<(length);
    bool saving = ar->mode == 4 || ar->mode == 2 || ar->mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            data[i].Serialize(ar);
    }
    if (!saving)
    {
        FxArray replacement(length);
        for (unsigned int i = 0; i < length; ++i)
        {
            FxString *item = replacement.data + i;
            new (item) FxString;
            item->Serialize(ar);
        }
        replacement.count = length;
        SwapFxStringPtr(data, replacement.data);
        SwapPropUint(capacity, replacement.capacity);
        SwapPropUint(count, replacement.count);
    }
    return *ar;
}

// FUNCTION: 0x00A13940
template <> void FxArray<FxString>::Clear()
{
    FxArray<FxString>::DestroyRange(data, data + count);
    FxFree(data, capacity * sizeof(FxString));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A13980
FxFaceGraphNodeUserProperty::FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty &other)
    : FxNamedObject(other), propertyType(other.propertyType), integerProperty(other.integerProperty),
      realProperty(other.realProperty), strings(other.strings)
{
}

// FUNCTION: 0x00A13A00
FxFaceGraphNodeUserProperty::~FxFaceGraphNodeUserProperty()
{
}

// FUNCTION: 0x00A13A90
template <> FxArray<FxString> &FxArray<FxString>::operator=(const FxArray &source)
{
    FxArray local(source);
    FxString *oldData = data;
    data = local.data;
    unsigned oldCapacity = capacity;
    capacity = local.capacity;
    static_cast<volatile unsigned &>(local.capacity) = oldCapacity;
    unsigned oldCount = count;
    count = local.count;
    local.count = oldCount;
    local.data = oldData;
    return *this;
}

template <> inline FxArray<FxString>::FxArray(DefaultConstruct)
{
    data = 0;
    capacity = 0;
    count = 0;
}

// FUNCTION: 0x00A13B00
FxFaceGraphNodeUserProperty::FxFaceGraphNodeUserProperty(int type)
    : propertyType(type), integerProperty(0), realProperty(0.0f)
{
    if (propertyType == 3)
    {
        strings.Reserve(1);
        FxString value;
        strings.PushBack(value);
        // PushBack copies its argument, leaving this empty string unchanged.
        __assume(!value.buf.data && !value.buf.size);
    }
}

// FUNCTION: 0x00A13BB0 OC3Ent::Face::FxFaceGraphNodeUserProperty::`scalar deleting destructor'

// FUNCTION: 0x00A13BD0
FxFaceGraphNodeUserProperty &FxFaceGraphNodeUserProperty::operator=(const FxFaceGraphNodeUserProperty &other)
{
    if (this != &other)
    {
        FxNamedObject::operator=(other);
        propertyType = other.propertyType;
        integerProperty = other.integerProperty;
        realProperty = other.realProperty;
        strings = other.strings;
    }
    return *this;
}

// FUNCTION: 0x00A13C10
void FxFaceGraphNodeUserProperty::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    arc.SerializeClassVersion("FxFaceGraphNodeUserProperty", 0, 0);
    unsigned int type = propertyType;
    strings.Serialize(arc.operator<<(type).operator<<(integerProperty).operator<<(realProperty));
    propertyType = type;
}

// FUNCTION: 0x00A13C70
FxObject *FUN_00A13C70()
{
    return new FxFaceGraphNodeUserProperty(0);
}

// FUNCTION: 0x00A13CE0
FxClass *FxFaceGraphNodeUserProperty::ConstructClassDesc()
{
    return new FxClass("FxFaceGraphNodeUserProperty", 0,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxFaceGraphNodeUserProperty), FUN_00A13C70);
}

// FUNCTION: 0x00A13D70
FxClass *FxFaceGraphNodeUserProperty::vf00()
{
    FxClass *type = g_fxFaceGraphNodeUserPropertyClass;
    if (!type)
        g_fxFaceGraphNodeUserPropertyClass = type = FxFaceGraphNodeUserProperty::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A13D90
void FxFaceGraphNodeUserProperty::vf04()
{
    FxClass *type = g_fxFaceGraphNodeUserPropertyClass;
    if (!type)
        g_fxFaceGraphNodeUserPropertyClass = type = FxFaceGraphNodeUserProperty::ConstructClassDesc();
    type->GetCurrentVersion();
}

} // namespace Face
} // namespace OC3Ent
