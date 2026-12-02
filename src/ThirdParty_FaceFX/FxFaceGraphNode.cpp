#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include <intrin.h>
#include <new>

namespace Stub
{
OC3Ent::Face::FxObject *ReturnZero();
}

namespace OC3Ent
{
namespace Face
{

template <> __forceinline FxArray<FxFaceGraphNodeLink>::FxArray(unsigned int reserve)
{
    if (reserve == 0)
        data = 0;
    else
        data = static_cast<FxFaceGraphNodeLink *>(FxAlloc(reserve * sizeof(*data)));
    capacity = reserve;
    count = 0;
}

template <class T> static __forceinline void SerializeGraphElement(T *node, FxArchive &arc)
{
    node->Serialize(arc);
}

FxClass *FUN_00A0DBC0(const FxName &name);

template <> __declspec(noalias) FxArchive &FxArray<char>::Serialize(FxArchive &archive);

void ConstructDefaultUserProperty(FxFaceGraphNodeUserProperty *);

template <> void FxArray<FxFaceGraphNodeLink>::Clear();
template <> void FxArray<FxFaceGraphNodeUserProperty>::Clear();

template <> inline FxArray<FxFaceGraphNodeUserProperty>::~FxArray();

template <> inline FxArray<FxFaceGraphNodeLink>::~FxArray();

template <> __forceinline FxArray<FxFaceGraphNode *>::~FxArray()
{
    FxFree(data, capacity * sizeof(FxFaceGraphNode *));
    data = 0;
    count = 0;
    capacity = 0;
}

extern FxClass *DAT_00C4BDA4;
FxClass *CreateFxNamedObjectClass();

extern FxClass *DAT_00C4BDB0;
FxClass *CreateFxFaceGraphNodeClass();

// Serializes a node pointer using its archive index and type name.
// FUNCTION: 0x00A11620
FxArchive &FUN_00A11620(FxArchive &archive, FxFaceGraphNode *&node)
{
    FxArchive *ar = &archive;
    if (ar->IsLoading())
    {
        unsigned index = -1;
        ar->FUN_00A0E350(index);
        if (index != -1)
        {
            FxFaceGraphNode *found = static_cast<FxFaceGraphNode *>(ar->GetObject(index));
            if (found)
            {
                node = found;
                return *ar;
            }

            FxClass *item;
            if (ar->GetArchiveVersion() >= 0x640)
            {
                FxName name;
                archive << name;
                item = FUN_00A0DBC0(name);
            }
            else
            {
                FxArray<char> text;
                reinterpret_cast<FxString &>(text).Serialize(&archive);
                char *str = text.data;
                if (!str)
                {
                    str = static_cast<char *>(FxAlloc(16));
                    unsigned oldCapacity = text.capacity;
                    text.data = str;
                    text.capacity = 16;
                    text.count = 0;
                    FxFree(0, oldCapacity);
                }
                str[text.count] = '\0';
                FxName name(str);
                item = FUN_00A0DBC0(name);
            }

            unsigned version;
            ar->FUN_00A0E350(version);
            if (item)
            {
                FxFaceGraphNode *obj = static_cast<FxFaceGraphNode *>(item->FUN_00A0DB90());
                if (obj)
                {
                    obj->Serialize(archive);
                    node = obj;
                    ar->FUN_00A0E590(obj, index);
                }
            }
        }
        else
        {
            node = 0;
        }
    }
    else
    {
        if (node)
        {
            bool missing = ar->FindObject(node) == -1;
            unsigned index = ar->FUN_00A0E590(node, -1);
            ar->FUN_00A0E350(index);
            if (missing)
            {
                FxName name(node->vf00()->GetName());
                unsigned version = node->vf00()->GetSize();
                (archive << name).FUN_00A0E350(version);
                node->Serialize(archive);
            }
        }
        else
        {
            unsigned index = -1;
            ar->FUN_00A0E350(index);
        }
    }
    return *ar;
}

// FUNCTION: 0x00A13DB0
FxClass *CreateFxFaceGraphNodeClass()
{
    return new FxClass("FxFaceGraphNode", 2, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = CreateFxNamedObjectClass()),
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

// FUNCTION: 0x00A13FA0
unsigned int FxFaceGraphNode::FUN_00A13FA0(const FxName &name)
{
    unsigned int count = userProperties.count;
    unsigned int i = 0;
    if (count > 0)
    {
        unsigned int offset = 0;
        do
        {
            FxFaceGraphNodeUserProperty *property =
                reinterpret_cast<FxFaceGraphNodeUserProperty *>(reinterpret_cast<char *>(userProperties.data) + offset);
            if (property->name == name)
                return i;
            ++i;
            offset += sizeof(FxFaceGraphNodeUserProperty);
        } while (i < count);
    }
    return static_cast<unsigned int>(-1);
}

// FUNCTION: 0x00A14000
FxFaceGraphNodeUserProperty &FxFaceGraphNode::FUN_00A14000(unsigned int index)
{
    return userProperties.data[index];
}

// FUNCTION: 0x00A14010
void FxFaceGraphNode::vfunction6(FxFaceGraphNode *dst)
{
    if (dst)
    {
        dst->SetName(name);
        dst->unk10 = unk10;
        dst->unk14 = unk14;
        dst->unk18 = unk18;
        unsigned int count = userProperties.count;
        for (unsigned int i = 0; i < count; ++i)
        {
            FxFaceGraphNodeUserProperty &property = userProperties.data[i];
            unsigned int index = dst->FUN_00A13FA0(property.name);
            if (index != static_cast<unsigned int>(-1))
                dst->userProperties.data[index].operator=(property);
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
    FxFree(data, capacity * sizeof(FxFaceGraphNodeLink));
    data = 0;
    count = 0;
    capacity = 0;
}

static __forceinline void ClearUserProperties(FxArrayFields<FxFaceGraphNodeUserProperty> &storage)
{
    FxFaceGraphNodeUserProperty *end = storage.data + storage.count;
    for (FxFaceGraphNodeUserProperty *property = storage.data; property != end; ++property)
    {
        if (property)
            property->~FxFaceGraphNodeUserProperty();
    }
    FxFree(storage.data, storage.capacity * sizeof(FxFaceGraphNodeUserProperty));
    storage.data = 0;
    storage.count = 0;
    storage.capacity = 0;
}

FxArrayStorage<FxFaceGraphNodeUserProperty>::~FxArrayStorage()
{
    ClearUserProperties(*this);
}

// FUNCTION: 0x00A140E0
template <> void FxArray<FxFaceGraphNodeUserProperty>::Clear()
{
    ClearUserProperties(*this);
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
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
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
        unsigned length;
        if (capacity == 0)
            length = 1;
        else
            length = capacity * 2;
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
        unsigned i = replacement.count;
        CopyGraphNodeProperty(storage + i, value);

        FxFaceGraphNodeUserProperty *oldData = data;
        static_cast<FxFaceGraphNodeUserProperty *volatile &>(data) = storage;
        static_cast<FxFaceGraphNodeUserProperty *volatile &>(replacement.data) = oldData;
        unsigned oldCapacity = capacity;
        static_cast<volatile unsigned &>(capacity) = length;
        static_cast<volatile unsigned &>(replacement.capacity) = oldCapacity;
        unsigned oldCount = count;
        count = i + 1;
        replacement.count = oldCount;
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
        unsigned int version = 0;
        arc.FUN_00A0E2E0(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.FUN_00A0E350(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeGraphElement(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxFaceGraphNodeLink *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructGraphNodeLink(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxFaceGraphNodeLink *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        FxSwap(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return arc;
}

// FUNCTION: 0x00A14500
template <> FxArchive &FxArray<FxFaceGraphNodeUserProperty>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned int version = 0;
        arc.FUN_00A0E2E0(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.FUN_00A0E350(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeGraphElement(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxFaceGraphNodeUserProperty *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructDefaultUserProperty(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxFaceGraphNodeUserProperty *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        FxSwap(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return arc;
}

// FUNCTION: 0x00A14660
template <> inline FxArray<FxFaceGraphNodeLink>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A14670
template <> inline FxArray<FxFaceGraphNodeUserProperty>::~FxArray()
{
}

// FUNCTION: 0x00A14680
FxFaceGraphNode::~FxFaceGraphNode()
{
}

// FUNCTION: 0x00A14710
FxClass *FxFaceGraphNode::vf00()
{
    FxClass *type = DAT_00C4BDB0;
    if (!type)
        DAT_00C4BDB0 = type = CreateFxFaceGraphNodeClass();
    return type;
}

// FUNCTION: 0x00A14730
void FxFaceGraphNode::vf04()
{
    FxClass *type = DAT_00C4BDB0;
    if (!type)
        DAT_00C4BDB0 = type = CreateFxFaceGraphNodeClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A14750
bool FxFaceGraphNode::vf18(const FxFaceGraphNodeLink &link)
{
    links.PushBack(link);
    return true;
}

// FUNCTION: 0x00A14770
void FxFaceGraphNode::FUN_00A14770(const FxFaceGraphNodeUserProperty &property)
{
    if (FUN_00A13FA0(property.name) == static_cast<unsigned int>(-1))
        userProperties.PushBack(property);
}

// FUNCTION: 0x00A14790
FxFaceGraphNode::FxFaceGraphNode() : unkC(false), unk10(0.0f), unk14(1.0f), unk18(0), flag34(true)
{
    _ReadWriteBarrier();
}

// FUNCTION: 0x00A14820
void FxFaceGraphNode::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    unsigned short version = arc.FUN_00A0F520("FxFaceGraphNode", 0, 0);
    unsigned int operation = unk18;
    links.Serialize(arc.FUN_00A0E3C0(unk10).FUN_00A0E3C0(unk14).FUN_00A0E350(operation));
    unk18 = operation;
    if (version >= 1)
        userProperties.Serialize(arc);
    if (version >= 2)
    {
        unsigned int outputCount = nodes.count;
        arc.FUN_00A0E350(outputCount);
        if (arc.IsLoading())
            nodes.Reserve(outputCount);
    }
}
// FUNCTION: 0x00A1A6E0
template <> void FxArray<FxFaceGraphNodeUserProperty>::Reserve(unsigned int n)
{
    if (n > capacity)
    {
        FxArray pending(n);
        while (pending.count < count)
        {
            const FxFaceGraphNodeUserProperty *source = data + pending.count;
            FxFaceGraphNodeUserProperty *destination = pending.data + pending.count;
            new (destination) FxFaceGraphNodeUserProperty(*source);
            ++pending.count;
        }
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
}

} // namespace Face
} // namespace OC3Ent
