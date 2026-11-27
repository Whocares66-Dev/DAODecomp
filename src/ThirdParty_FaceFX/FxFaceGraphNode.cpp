#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"

namespace Stub { OC3Ent::Face::FxObject* ReturnZero(); }

namespace OC3Ent {
namespace Face {


template<> __forceinline FxArray<FxFaceGraphNodeLink>::FxArray(unsigned int reserve)
{
    if (reserve == 0)
        data = 0;
    else
        data = static_cast<FxFaceGraphNodeLink*>(FxAlloc(reserve * sizeof(*data)));
    capacity = reserve;
    count = 0;
}


template<> void FxArray<FxFaceGraphNodeLink>::Clear();
template<> void FxArray<FxFaceGraphNodeUserProperty>::Clear();

template<>
__forceinline FxArray<FxFaceGraphNode*>::~FxArray()
{
    FxFree(data, capacity * sizeof(FxFaceGraphNode*));
    data = 0;
    count = 0;
    capacity = 0;
}

extern FxClass* DAT_00C4BDA4;
FxClass* CreateFxNamedObjectClass();

extern FxClass* DAT_00C4BDB0;
FxClass* CreateFxFaceGraphNodeClass();

// FUNCTION: 0x00A13DB0
FxClass* CreateFxFaceGraphNodeClass()
{
    return new FxClass("FxFaceGraphNode", 2,
        DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = CreateFxNamedObjectClass()),
        sizeof(FxFaceGraphNode), Stub::ReturnZero);
}

// FUNCTION: 0x00A13E40
void FxFaceGraphNode::FUN_00A13E40(float value)
{
    unk10 = value;
}

// FUNCTION: 0x00A13E50
void FxFaceGraphNode::FUN_00A13E50(float value)
{
    unk14 = value;
}

// FUNCTION: 0x00A13E60
void CopyGraphNodeLink(FxFaceGraphNodeLink* destination, const FxFaceGraphNodeLink& source)
{
    new (destination) FxFaceGraphNodeLink(source);
}

// FUNCTION: 0x00A13EB0
void CopyGraphNodeProperty(FxFaceGraphNodeUserProperty* destination, const FxFaceGraphNodeUserProperty& source)
{
    new (destination) FxFaceGraphNodeUserProperty(source);
}

// FUNCTION: 0x00A13F00
void ConstructGraphNodeLink(FxFaceGraphNodeLink* link)
{
    new (link) FxFaceGraphNodeLink;
}

// FUNCTION: 0x00A13FA0
unsigned int FxFaceGraphNode::FUN_00A13FA0(const FxName& name)
{
    unsigned int count = userProperties.count;
    unsigned int i = 0;
    if (count > 0) {
        unsigned int offset = 0;
        do {
            FxFaceGraphNodeUserProperty* property = reinterpret_cast<FxFaceGraphNodeUserProperty*>(
                reinterpret_cast<char*>(userProperties.data) + offset);
            if (property->name == name)
                return i;
            ++i;
            offset += sizeof(FxFaceGraphNodeUserProperty);
        } while (i < count);
    }
    return static_cast<unsigned int>(-1);
}

// FUNCTION: 0x00A14000
FxFaceGraphNodeUserProperty& FxFaceGraphNode::FUN_00A14000(unsigned int index)
{
    return userProperties.data[index];
}

// FUNCTION: 0x00A14010
void FxFaceGraphNode::vfunction6(FxFaceGraphNode* dst)
{
    if (dst) {
        dst->SetName(name);
        dst->unk10 = unk10;
        dst->unk14 = unk14;
        dst->unk18 = unk18;
        unsigned int count = userProperties.count;
        for (unsigned int i = 0; i < count; ++i) {
            FxFaceGraphNodeUserProperty& property = userProperties.data[i];
            unsigned int index = dst->FUN_00A13FA0(property.name);
            if (index != static_cast<unsigned int>(-1))
                dst->userProperties.data[index].operator=(property);
        }
    }
}

// FUNCTION: 0x00A14080
template<>
void FxArray<FxFaceGraphNodeLink>::Clear()
{
    FxFaceGraphNodeLink* end = data + count;
    for (FxFaceGraphNodeLink* link = data; link != end; ++link) {
        if (link)
            link->~FxFaceGraphNodeLink();
    }
    FxFree(data, capacity * sizeof(FxFaceGraphNodeLink));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A140E0
template<>
void FxArray<FxFaceGraphNodeUserProperty>::Clear()
{
    FxFaceGraphNodeUserProperty* end = data + count;
    for (FxFaceGraphNodeUserProperty* property = data; property != end; ++property) {
        if (property)
            property->~FxFaceGraphNodeUserProperty();
    }
    FxFree(data, capacity * sizeof(FxFaceGraphNodeUserProperty));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A14140
template<> void FxArray<FxFaceGraphNodeLink>::PushBack(const FxFaceGraphNodeLink& value) {
    if (count >= capacity) {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.count < count) {
            const FxFaceGraphNodeLink* src = data + temp.count;
            FxFaceGraphNodeLink* dest = temp.data + temp.count;
            new (dest) FxFaceGraphNodeLink(*src);
            ++temp.count;
        }
        CopyGraphNodeLink(temp.data + temp.count, value);
        ++temp.count;
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    } else {
        CopyGraphNodeLink(data + count, value);
        ++count;
    }
}

// FUNCTION: 0x00A14660
template<>
inline FxArray<FxFaceGraphNodeLink>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A14670
template<>
inline FxArray<FxFaceGraphNodeUserProperty>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A14680
FxFaceGraphNode::~FxFaceGraphNode()
{
}

// FUNCTION: 0x00A14710
FxClass* FxFaceGraphNode::vf00()
{
    FxClass* type = DAT_00C4BDB0;
    if (!type)
        DAT_00C4BDB0 = type = CreateFxFaceGraphNodeClass();
    return type;
}

// FUNCTION: 0x00A14730
void FxFaceGraphNode::vf04()
{
    FxClass* type = DAT_00C4BDB0;
    if (!type)
        DAT_00C4BDB0 = type = CreateFxFaceGraphNodeClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A14750
bool FxFaceGraphNode::vf18(const FxFaceGraphNodeLink& link)
{
    links.PushBack(link);
    return true;
}

// FUNCTION: 0x00A14770
void FxFaceGraphNode::FUN_00A14770(const FxFaceGraphNodeUserProperty& property)
{
    if (FUN_00A13FA0(property.name) == static_cast<unsigned int>(-1))
        userProperties.PushBack(property);
}

// FUNCTION: 0x00A14820
void FxFaceGraphNode::Serialize(FxArchive& arc)
{
    FxNamedObject::Serialize(arc);
    unsigned short version = arc.FUN_00A0F520("FxFaceGraphNode", 0, 0);
    unsigned int operation = unk18;
    links.Serialize(arc.FUN_00A0E3C0(unk10).FUN_00A0E3C0(unk14).FUN_00A0E350(operation));
    unk18 = operation;
    if (version >= 1)
        userProperties.Serialize(arc);
    if (version >= 2) {
        unsigned int outputCount = nodes.count;
        arc.FUN_00A0E350(outputCount);
        if (arc.IsLoading())
            nodes.Reserve(outputCount);
    }
}

}
}

