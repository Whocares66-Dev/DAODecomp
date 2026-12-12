#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "OC3Ent/Face/FxArraySerialize.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"
#include <new>

void ConstructAtFxString(OC3Ent::Face::FxString *storage, const OC3Ent::Face::FxString &source);

namespace OC3Ent
{
namespace Face
{

template <> inline FxArray<FxString>::FxArray(unsigned int length) : FxArrayStorage<FxString>(length)
{
}

template <> inline FxArray<FxString>::~FxArray()
{
}

extern FxClass *g_fxNamedObjectClass;
FxObject *FUN_00A13C70();

FxClass *g_fxFaceGraphNodeUserPropertyClass;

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
        FxArrayBase<char> replacement(value.buf);
        destination->buf.Swap(replacement);
    }
}

// FUNCTION: 0x00A133A0 OC3Ent::Face::FxArray<OC3Ent::Face::FxString>::DestroyRange
template void FxArray<FxString>::DestroyRange(FxString *, FxString *);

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

// FUNCTION: 0x00A134E0
template <> void FxArray<FxString>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArrayStorage<FxString> temp(n);
        while (temp.count < count)
        {
            const FxString &source = data[temp.count];
            FxString *destination = temp.data + temp.count;
            new (destination) FxString(source);
            ++temp.count;
        }
        Swap(temp);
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
        Swap(replacement);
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
    unsigned int length;
    SerializeArrayLength(archive, count, length);
    if (archive.IsSaving())
    {
        for (unsigned int i = 0; i < length; ++i)
            data[i].Serialize(&archive);
    }
    else
    {
        FxArray replacement(length);
        for (unsigned int i = 0; i < length; ++i)
        {
            FxString *item = replacement.data + i;
            new (item) FxString;
            item->Serialize(&archive);
        }
        replacement.count = length;
        Swap(replacement);
    }
    return archive;
}

// FUNCTION: 0x00A13940
template <> void FxArray<FxString>::Clear()
{
    FxArray<FxString>::DestroyRange(data, data + count);
    ReleaseStorage();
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
    Swap(local);
    return *this;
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
