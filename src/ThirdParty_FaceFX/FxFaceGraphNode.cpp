#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include <new>

namespace OC3Ent
{
namespace Face
{

static FxObject *ReturnNullObject()
{
    return 0;
}

template <> inline FxArray<FxFaceGraphNodeLink>::FxArray(unsigned int reserve)
{
    Initialize(reserve);
}

extern FxClass *g_fxNamedObjectClass;

FxClass *g_fxFaceGraphNodeClass;

// FUNCTION: 0x00A13E40
void FxFaceGraphNode::SetMin(float value)
{
    minVal = value;
}

// FUNCTION: 0x00A13E50
void FxFaceGraphNode::SetMax(float value)
{
    maxVal = value;
}

// FUNCTION: 0x00A13E60
void CopyGraphNodeLink(FxFaceGraphNodeLink *destination, const FxFaceGraphNodeLink &source)
{
    new (destination) FxFaceGraphNodeLink(source);
}

// FUNCTION: 0x00A13EB0
void CopyGraphNodeProperty(FxFaceGraphNodeUserProperty *destination, const FxFaceGraphNodeUserProperty &source)
{
    new (destination) FxFaceGraphNodeUserProperty(source);
}

// FUNCTION: 0x00A13F00
void ConstructGraphNodeLink(FxFaceGraphNodeLink *link)
{
    new (link) FxFaceGraphNodeLink;
}

// FUNCTION: 0x00A13F50
void ConstructDefaultUserProperty(FxFaceGraphNodeUserProperty *property)
{
    new (property) FxFaceGraphNodeUserProperty(0);
}

// FUNCTION: 0x00A13FA0
unsigned int FxFaceGraphNode::FindUserProperty(const FxName &name)
{
    unsigned int count = userProperties.count;
    for (unsigned int i = 0; i < count; ++i)
    {
        FxFaceGraphNodeUserProperty &property = userProperties.data[i];
        if (property.name == name)
            return i;
    }
    return static_cast<unsigned int>(-1);
}

// FUNCTION: 0x00A14000
FxFaceGraphNodeUserProperty &FxFaceGraphNode::GetUserProperty(unsigned int index)
{
    return userProperties.data[index];
}

// FUNCTION: 0x00A14010
void FxFaceGraphNode::vfunction6(FxFaceGraphNode *dst)
{
    if (dst)
    {
        dst->SetName(name);
        dst->minVal = minVal;
        dst->maxVal = maxVal;
        dst->inputOp = inputOp;
        unsigned int count = userProperties.count;
        for (unsigned int i = 0; i < count; ++i)
        {
            FxFaceGraphNodeUserProperty &property = userProperties.data[i];
            unsigned int index = dst->FindUserProperty(property.name);
            if (index != static_cast<unsigned int>(-1))
                dst->userProperties.data[index] = property;
        }
    }
}

// FUNCTION: 0x00A14080
template <> void FxArray<FxFaceGraphNodeLink>::Clear()
{
    FxFaceGraphNodeLink *end = data + count;
    for (FxFaceGraphNodeLink *link = data; link != end; ++link)
    {
        if (link)
            link->~FxFaceGraphNodeLink();
    }
    ReleaseStorage();
}

// FUNCTION: 0x00A14660
template <> inline FxArray<FxFaceGraphNodeLink>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A140E0
template <> void FxArray<FxFaceGraphNodeUserProperty>::Clear()
{
    FxFaceGraphNodeUserProperty *end = data + count;
    for (FxFaceGraphNodeUserProperty *property = data; property != end; ++property)
    {
        if (property)
            property->~FxFaceGraphNodeUserProperty();
    }
    ReleaseStorage();
}

// FUNCTION: 0x00A14140
template <> void FxArray<FxFaceGraphNodeLink>::PushBack(const FxFaceGraphNodeLink &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.count < count)
        {
            const FxFaceGraphNodeLink *src = data + temp.count;
            FxFaceGraphNodeLink *dest = temp.data + temp.count;
            new (dest) FxFaceGraphNodeLink(*src);
            ++temp.count;
        }
        CopyGraphNodeLink(temp.data + temp.count, value);
        ++temp.count;
        Swap(temp);
    }
    else
    {
        CopyGraphNodeLink(data + count, value);
        ++count;
    }
}

// FUNCTION: 0x00A14270
template <> void FxArray<FxFaceGraphNodeUserProperty>::PushBack(const FxFaceGraphNodeUserProperty &value)
{
    if (count >= capacity)
    {
        unsigned length = capacity == 0 ? 1 : capacity * 2;
        FxArray replacement(length);
        FxFaceGraphNodeUserProperty *storage = replacement.data;
        while (replacement.count < count)
        {
            unsigned i = replacement.count;
            const FxFaceGraphNodeUserProperty &source = data[i];
            FxFaceGraphNodeUserProperty *destination = storage + i;
            new (destination) FxFaceGraphNodeUserProperty(source);
            replacement.count = i + 1;
        }
        CopyGraphNodeProperty(storage + replacement.count, value);
        ++replacement.count;
        Swap(replacement);
    }
    else
    {
        CopyGraphNodeProperty(data + count, value);
        ++count;
    }
}

// FUNCTION: 0x00A143A0
template <> FxArchive &FxArray<FxFaceGraphNodeLink>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned short version = 0;
        arc << version;
    }
    unsigned int length = count;
    arc << length;
    if (arc.IsSaving())
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeArrayElement(data + i, arc);
    }
    else
    {
        FxArray pending(length);
        for (unsigned int i = 0; i < length; ++i)
        {
            FxFaceGraphNodeLink *item = pending.data + i;
            ConstructGraphNodeLink(item);
            item->Serialize(arc);
        }
        pending.count = length;
        Swap(pending);
    }
    return arc;
}

// FUNCTION: 0x00A14500
template <> FxArchive &FxArray<FxFaceGraphNodeUserProperty>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned short version = 0;
        arc << version;
    }
    unsigned int length = count;
    arc << length;
    if (arc.IsSaving())
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeArrayElement(data + i, arc);
    }
    else
    {
        FxArray pending(length);
        for (unsigned int i = 0; i < length; ++i)
        {
            FxFaceGraphNodeUserProperty *item = pending.data + i;
            ConstructDefaultUserProperty(item);
            item->Serialize(arc);
        }
        pending.count = length;
        Swap(pending);
    }
    return arc;
}

// FUNCTION: 0x00A14670 OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>::~FxArray

// FUNCTION: 0x00A14680
FxFaceGraphNode::~FxFaceGraphNode()
{
}

// FUNCTION: 0x00A14710
FxClass *FxFaceGraphNode::vf00()
{
    FxClass *type = g_fxFaceGraphNodeClass;
    if (!type)
        g_fxFaceGraphNodeClass = type = FxFaceGraphNode::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A14730
void FxFaceGraphNode::vf04()
{
    FxClass *type = g_fxFaceGraphNodeClass;
    if (!type)
        g_fxFaceGraphNodeClass = type = FxFaceGraphNode::ConstructClassDesc();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A13DB0
FxClass *FxFaceGraphNode::ConstructClassDesc()
{
    return new FxClass("FxFaceGraphNode", 2,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxFaceGraphNode), ReturnNullObject);
}

// FUNCTION: 0x00A14750
bool FxFaceGraphNode::vf18(const FxFaceGraphNodeLink &link)
{
    links.PushBack(link);
    return true;
}

// FUNCTION: 0x00A14770
void FxFaceGraphNode::AddUserProperty(const FxFaceGraphNodeUserProperty &property)
{
    if (FindUserProperty(property.name) == static_cast<unsigned int>(-1))
        userProperties.PushBack(property);
}

// FUNCTION: 0x00A14790
FxFaceGraphNode::FxFaceGraphNode()
    : hasBeenVisited(false), minVal(0.0f), maxVal(1.0f), inputOp(0), links(0u), nodes(0u), flag34(true),
      userProperties(0u)
{
}

// FUNCTION: 0x00A14820
void FxFaceGraphNode::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    unsigned short version = arc.SerializeClassVersion("FxFaceGraphNode", 0, 0);
    unsigned int operation = inputOp;
    links.Serialize(arc << minVal << maxVal << operation);
    inputOp = operation;
    if (version >= 1)
        userProperties.Serialize(arc);
    if (version >= 2)
    {
        unsigned int outputCount = nodes.count;
        arc << outputCount;
        if (arc.IsLoading())
            nodes.Reserve(outputCount);
    }
}

// Folded with Stub::GetDword_0x40 at 0x00875210.
unsigned int FxFaceGraphNode::GetNumUserProperties() const
{
    return userProperties.count;
}

} // namespace Face
} // namespace OC3Ent
