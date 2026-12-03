#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include "OC3Ent/Face/FxLinkFn.h"
#include <new>
#include <intrin.h>

bool FUN_00A08D30(OC3Ent::Face::FxString &lhs, OC3Ent::Face::FxString &rhs);

namespace OC3Ent
{
namespace Face
{

template <>
__forceinline FxArray<FxAnim::NamedValue>::FxArray(unsigned int reserve) : FxArrayStorage<FxAnim::NamedValue>(reserve)
{
}

template <class T> static __forceinline void ConstructInline(T *destination, const T &source)
{
    new (destination) T(&source);
}

void CopyConstructMasterBoneEntry(FxMasterBoneListEntry *, const FxMasterBoneListEntry *);
void FUN_00A1AA50(FxCompiledFaceGraphLink *destination, const FxCompiledFaceGraphLink *source);
void FUN_00A1AAB0(FxCompiledFaceGraphLink *);
FxArchive &FUN_00A1A880(FxArchive &, FxCompiledFaceGraphLink &);

template <class T> static __forceinline T *AllocateArrayStorage(unsigned int length)
{
    return length == 0 ? 0 : static_cast<T *>(FxAlloc(length * sizeof(T)));
}

template <> __forceinline FxArray<FxMasterBoneListEntry>::FxArray(unsigned int length)
{
    data = AllocateArrayStorage<FxMasterBoneListEntry>(length);
    capacity = length;
    count = 0;
}

template <class T> static __forceinline void SerializeArrayElement(T *element, FxArchive &archive)
{
    element->Serialize(archive);
}

template <> __forceinline FxArray<FxAnimGroup>::FxArray(unsigned int length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxAnimGroup *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

template <> __forceinline FxArray<FxChannelNodeState>::FxArray(unsigned int length)
{
    capacity = length;
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxChannelNodeState *>(FxAlloc(length * sizeof(*data)));
    count = 0;
}

void ConstructAtFxAnim(FxAnim *animation);

void ConstructAtFxAnimGroup(FxAnimGroup *);

void FUN_00A192E0(FxArchive &archive, FxMasterBoneListEntry &entry);
void FUN_00A193F0(FxMasterBoneListEntry *entry);
void ConstructAtFxAnimCurve(FxAnimCurve *);

void FUN_00A1B970(FxCompiledFaceGraphNode *, const FxCompiledFaceGraphNode &);

void FUN_00A1B9C0(FxCompiledFaceGraphNode *);
FxArchive &FUN_00A1B870(FxArchive &, FxCompiledFaceGraphNode &);

template <> __forceinline FxArray<FxCompiledFaceGraphNode>::FxArray(unsigned int length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxCompiledFaceGraphNode *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

void ConstructAtFxBone(FxBone *);
template <> inline FxArray<FxAnimGroup>::~FxArray();

FxArchive &FUN_00A11620(FxArchive &, FxFaceGraphNode *&);

static __forceinline unsigned int *AllocateWordStorage(unsigned length)
{
    if (length == 0)
        return 0;
    return static_cast<unsigned int *>(FxAlloc(length * sizeof(unsigned int)));
}

template <> __forceinline FxArray<unsigned int>::FxArray(unsigned length)
{
    data = AllocateWordStorage(length);
    capacity = length;
    count = 0;
}

template <> __forceinline FxArray<unsigned int>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> __forceinline FxArray<FxFaceGraphNode *>::FxArray(unsigned int length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxFaceGraphNode **>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

template <> __forceinline FxArray<FxFaceGraphNode *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

static __forceinline bool WriteNodes(FxArray<FxFaceGraphNode *> &nodes, FxArchive &archive, unsigned &count)
{
    if (archive.mode == 4 || archive.mode == 2 || archive.mode == 3)
    {
        for (unsigned i = 0; i < count; ++i)
            FUN_00A11620(archive, nodes.data[i]);
        return true;
    }
    return false;
}

void DestroyNodeGroups(FxFaceGraphNodeGroup *, FxFaceGraphNodeGroup *);

__forceinline FxFaceGraphNodeGroup::FxFaceGraphNodeGroup(const FxFaceGraphNodeGroup &other)
    : nodeType(other.nodeType), nodes(other.nodes)
{
}

template <> __forceinline FxArray<FxFaceGraphNodeGroup>::FxArray(unsigned length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxFaceGraphNodeGroup *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

template <> __forceinline FxArray<FxFaceGraphNodeGroup>::~FxArray()
{
    DestroyNodeGroups(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

static __forceinline void ClearAnimArray(FxArrayFields<FxAnim> &array)
{
    FxAnim *end = array.data + array.count;
    for (FxAnim *element = array.data; element != end; ++element)
        if (element)
            element->~FxAnim();
    FxFree(array.data, array.capacity * sizeof(*array.data));
    array.data = 0;
    array.count = 0;
    array.capacity = 0;
}

FxArrayStorage<FxAnim>::~FxArrayStorage()
{
    ClearAnimArray(*this);
}

// FUNCTION: 0x00A1A7D0
template <>
FxArray<FxFaceGraphNodeUserProperty>::FxArray(const FxArray &other)
    : FxArrayStorage<FxFaceGraphNodeUserProperty>(&other)
{
    while (count < other.count)
    {
        const FxFaceGraphNodeUserProperty *source = other.data + count;
        FxFaceGraphNodeUserProperty *destination = data + count;
        ::new (destination) FxFaceGraphNodeUserProperty(*source);
        ++count;
    }
}

// FUNCTION: 0x00A0A120
template <> void FxArray<FxAnimGroup>::Remove(unsigned int index)
{
    FxAnimGroup *current = data + index;
    while (current != data + count - 1)
    {
        *current = current[1];
        ++current;
    }
    --count;
    FxAnimGroup *last = data + count;
    if (last)
        last->~FxAnimGroup();
    memset(data + count, 0, sizeof(*last));
}

// FUNCTION: 0x00A0A240
template <> void FxArray<FxAnimGroup>::Clear()
{
    FxAnimGroup *end = data + count;
    for (FxAnimGroup *element = data; element != end; ++element)
        if (element)
            element->~FxAnimGroup();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0A390
template <> FxArchive &FxArray<FxAnimGroup>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned int version = 0;
        arc.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeArrayElement(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxAnimGroup *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxAnimGroup(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxAnimGroup *oldData = data;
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

// FUNCTION: 0x00A0A5F0
template <> FxArray<FxAnimGroup>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A0BE50
template <> void FxArray<FxChannelNodeState>::Reserve(unsigned int newCapacity)
{
    if (newCapacity > capacity)
    {
        FxArray pending(newCapacity);
        for (; pending.count < count; ++pending.count)
        {
            const FxChannelNodeState *source = static_cast<FxChannelNodeState *volatile &>(data) + pending.count;
            FxChannelNodeState *destination = pending.data + pending.count;
            new (destination) FxChannelNodeState(*source);
        }
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
}

// FUNCTION: 0x00A0BED0
template <> void FxArray<FxChannelNodeState>::PushBack(const FxChannelNodeState &item)
{
    if (count >= capacity)
    {
        FxArray replacement(capacity == 0 ? 1 : capacity * 2);
        for (; replacement.count < count; ++replacement.count)
        {
            const FxChannelNodeState *source = static_cast<FxChannelNodeState *volatile &>(data) + replacement.count;
            FxChannelNodeState *destination = replacement.data + replacement.count;
            new (destination) FxChannelNodeState(*source);
        }
        new (replacement.data + replacement.count) FxChannelNodeState(item);
        ++replacement.count;
        FxSwap(data, replacement.data);
        FxSwap(capacity, replacement.capacity);
        FxSwap(count, replacement.count);
    }
    else
    {
        new (data + count) FxChannelNodeState(item);
        ++count;
    }
}

// FUNCTION: 0x00A0BF90
template <> void FxArray<FxChannelNodeState>::Clear()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0C740
void ConstructAtFxAnimCurve(FxAnimCurve *curve)
{
    new (curve) FxAnimCurve;
}

// FUNCTION: 0x00A0C8B0
void ConstructAtFxName(FxName *name)
{
    new (name) FxName;
}

// FUNCTION: 0x00A0C980
template <> void FxArray<FxAnim>::Clear()
{
    ClearAnimArray(*this);
}

// FUNCTION: 0x00A0CBF0
template <> void FxArray<FxClass *>::Clear()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0CCF0
template <> void FxArray<FxAnim::NamedValue>::Clear()
{
    FxAnim::NamedValue *end = data + count;
    for (FxAnim::NamedValue *element = data; element != end; ++element)
        if (element)
            element->name.~FxName();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// Folded with FxArray<FxAnim::NamedValue>::Clear at 0x00A0CCF0.
FxArrayStorage<FxAnimBoneWeight>::~FxArrayStorage()
{
    FxAnimBoneWeight *end = data + count;
    for (FxAnimBoneWeight *entry = data; entry != end; ++entry)
        if (entry)
            entry->name.~FxName();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0CD40
template <> FxArray<FxAnimBoneWeight>::FxArray(const FxArray &other) : FxArrayStorage<FxAnimBoneWeight>(&other)
{
    for (; count < other.count;)
    {
        const FxAnimBoneWeight *s = other.data + count;
        FxAnimBoneWeight *d = data + count;
        new (d) FxAnimBoneWeight(*s);
        ++count;
    }
}

static __forceinline void SerializeBoneWeight(FxArchive &archive, FxAnim::NamedValue &bone)
{
    archive.SerializeClassVersion("FxAnimBoneWeight", 1, 0);
    (archive << bone.name).operator<<(bone.value);
}

// FUNCTION: 0x00A0CE00
template <> FxArchive &FxArray<FxAnim::NamedValue>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 1700 && archive.IsLoading())
    {
        unsigned int version = 0;
        archive.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    archive.operator<<(length);
    bool saving = archive.mode == 4 || archive.mode == 2 || archive.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeBoneWeight(archive, data[i]);
    }
    if (!saving)
    {
        FxArray pending(length);
        for (unsigned int i = 0; i < length; ++i)
        {
            FxAnim::NamedValue *current = pending.data + i;
            ConstructAtFxName(&current->name);
            SerializeBoneWeight(archive, *current);
        }
        FxAnim::NamedValue *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        FxSwap(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return archive;
}

// FUNCTION: 0x00A0D010
template <> inline FxArray<FxAnim::NamedValue>::~FxArray()
{
}

// FUNCTION: 0x00A0D6C0
template <> FxArray<FxAnim>::FxArray(const FxArray &other) : FxArrayStorage<FxAnim>(&other)
{
    while (count < other.count)
    {
        const FxAnim *source = other.data + count;
        FxAnim *destination = data + count;
        ::new (destination) FxAnim(*source);
        ++count;
    }
}

// FUNCTION: 0x00A0D770
template <> FxArray<FxAnim> &FxArray<FxAnim>::operator=(const FxArray &other)
{
    FxArray replacement(other);
    FxSwap(data, replacement.data);
    FxSwap(capacity, replacement.capacity);
    FxSwap(count, replacement.count);
    return *this;
}

// FUNCTION: 0x00A0D9B0
template <> FxArchive &FxArray<FxAnim>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned int version = 0;
        arc.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeArrayElement(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxAnim *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxAnim(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxAnim *oldData = data;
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

template <> inline FxArray<FxAnim>::~FxArray()
{
}

// FUNCTION: 0x00A0E430
template <> void FxArray<FxClass *>::PushBack(FxClass *const &value)
{
    if (count >= capacity)
    {
        struct Growth
        {
            FxClass **data;
            unsigned int capacity, count;
        } temp;
        if (capacity == 0)
            temp.capacity = 1;
        else
        {
            temp.capacity = capacity * 2;
            if (!temp.capacity)
            {
                temp.data = 0;
                goto copyElements;
            }
        }
        temp.data = (FxClass **)FxAlloc(temp.capacity * 4);
    copyElements:
        temp.count = 0;
        for (; temp.count < count; ++temp.count)
        {
            FxClass **dest = temp.data + temp.count;
            if (dest)
                *dest = data[temp.count];
        }
        FxClass **dest = temp.data + temp.count;
        if (dest)
            *dest = value;
        FxClass **old = data;
        data = temp.data;
        unsigned oldCapacity = capacity;
        (volatile unsigned &)capacity = temp.capacity;
        (volatile unsigned &)count = temp.count + 1;
        FxFree(old, oldCapacity * 4);
    }
    else
    {
        FxClass **p = data + count;
        if (p)
            *p = value;
        ++count;
    }
}

// FUNCTION: 0x00A0E920
void ConstructArchiveNameEntry(FxArchive::NameEntry *destination, const FxArchive::NameEntry &source)
{
    new (destination) FxArchive::NameEntry(source);
}

// FUNCTION: 0x00A0E9D0
template <> int FxArray<FxArchive::NameEntry>::FindText(FxString &value)
{
    unsigned int length = count;
    unsigned int index = 0;
    if (length > 0)
    {
        do
        {
            FxArchive::NameEntry &entry = data[index];
            if (FUN_00A08D30(entry.text, value))
                return index;
            ++index;
        } while (index < length);
    }
    return -1;
}

// FUNCTION: 0x00A0EAB0
template <> void FxArray<FxArchive::NameEntry>::Clear()
{
    FxArchive::NameEntry *end = data + count;
    for (FxArchive::NameEntry *entry = data; entry != end; ++entry)
        if (entry)
            entry->~NameEntry();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> inline FxArray<FxArchive::NameEntry>::~FxArray()
{
    Clear();
}

static __forceinline void CopyArchiveNameEntry(FxArchive::NameEntry *destination, const FxArchive::NameEntry &source)
{
    new (destination) FxArchive::NameEntry(&source);
}

// FUNCTION: 0x00A0EB00
template <> void FxArray<FxArchive::NameEntry>::PushBack(const FxArchive::NameEntry &value)
{
    if (count >= capacity)
    {
        unsigned n;
        FxArray tmp(capacity, n);
        for (; tmp.count < count; ++tmp.count)
        {
            _ReadWriteBarrier();
            CopyArchiveNameEntry(&tmp.data[tmp.count], data[tmp.count]);
        }
        ConstructArchiveNameEntry(&tmp.data[tmp.count], value);
        FxArchive::NameEntry *p = data;
        (FxArchive::NameEntry *volatile &)data = tmp.data;
        (FxArchive::NameEntry *volatile &)tmp.data = p;
        unsigned c = capacity;
        (unsigned volatile &)capacity = n;
        (unsigned volatile &)tmp.capacity = c;
        unsigned s = count;
        count = tmp.count + 1;
        tmp.count = s;
    }
    else
    {
        ConstructArchiveNameEntry(&data[count], value);
        ++count;
    }
}

// FUNCTION: 0x00A10880
void CopyConstructNamedValue(FxAnim::NamedValue *destination, const FxAnim::NamedValue &source)
{
    new (destination) FxAnim::NamedValue(source);
}

// FUNCTION: 0x00A108E0
template <> void FxArray<FxAnim::NamedValue>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArray temp(n);
        while (temp.count < count)
        {
            const FxAnim::NamedValue *source = data + temp.count;
            FxAnim::NamedValue *destination = temp.data + temp.count;
            new (destination) FxAnim::NamedValue(*source);
            ++temp.count;
        }
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
}

// FUNCTION: 0x00A109D0
template <> void FxArray<FxAnim::NamedValue>::PushBack(const FxAnim::NamedValue &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.count < count)
        {
            const FxAnim::NamedValue *source = data + temp.count;
            FxAnim::NamedValue *destination = temp.data + temp.count;
            new (destination) FxAnim::NamedValue(*source);
            ++temp.count;
        }
        CopyConstructNamedValue(temp.data + temp.count, value);
        ++temp.count;
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
    else
    {
        CopyConstructNamedValue(data + count, value);
        ++count;
    }
}

template <class T> static __forceinline void ReserveWordArray(FxArray<T> &array, unsigned length)
{
    if (length > array.capacity)
    {
        struct
        {
            T *storage;
            unsigned copied;
        } copy;
        T *&storage = copy.storage;
        if (!length)
            storage = 0;
        else
            storage = static_cast<T *>(FxAlloc(length * sizeof(*storage)));
        unsigned &i = copy.copied;
        i = 0;
        for (; i < array.count; ++i)
        {
            T *destination = storage + i;
            if (destination)
                *destination = array.data[i];
        }
        T *oldData = array.data;
        array.data = storage;
        unsigned oldCapacity = array.capacity;
        array.capacity = length;
        _ReadWriteBarrier();
        array.count = i;
        FxFree(oldData, oldCapacity * sizeof(*storage));
    }
}

// FUNCTION: 0x00A10B20
template <> void FxArray<unsigned int>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

// The executable folds these pointer-sized element instantiations with 0x00A10B20.
template <> void FxArray<FxLinkFn *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

template <> inline __declspec(noinline) void FxArray<FxFaceGraphNode *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

template <> void FxArray<FxClass *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

template <> void FxArray<FxObject *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

template <> __declspec(noalias) void FxArray<FxLinkFn *>::PushBack(FxLinkFn *const &value)
{
    FxPushBackPointer(*this, value);
}

// FUNCTION: 0x00A10B90
template <> FxArchive &FxArray<unsigned int>::Serialize(FxArchive &input)
{
    FxArchive *archive = &input;
    if (archive->GetArchiveVersion() < 1700 && archive->IsLoading())
    {
        unsigned version = 0;
        archive->operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned length = count;
    archive->operator<<(length);
    if (archive->mode == 4)
        goto save;
    if (archive->mode == 2)
        goto save;
    if (archive->mode == 3)
    {
    save:
        archive->SerializePODArray(data, length);
        return input;
    }
    {
        FxArray pending(length);
        archive->SerializePODArray(pending.data, length);
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        count = length;
    }
    return input;
}

// Folded with FxArray<unsigned int>::Serialize at 0x00A10B90.
template <> FxArchive &FxArray<float>::Serialize(FxArchive &input)
{
    FxArchive *archive = &input;
    if (archive->GetArchiveVersion() < 1700 && archive->IsLoading())
    {
        unsigned version = 0;
        archive->operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned length = count;
    archive->operator<<(length);
    if (archive->mode == 4)
        goto save;
    if (archive->mode == 2)
        goto save;
    if (archive->mode == 3)
    {
    save:
        archive->SerializePODArray(data, length);
        return input;
    }
    {
        FxArray<unsigned int> pending(length);
        archive->SerializePODArray(pending.data, length);
        FxSwap(reinterpret_cast<unsigned int *&>(data), pending.data);
        FxSwap(capacity, pending.capacity);
        count = length;
    }
    return input;
}

template <> __forceinline FxArray<FxLinkFn::Param>::FxArray(unsigned int reserve)
{
    if (reserve == 0)
        data = 0;
    else
        data = static_cast<FxLinkFn::Param *>(FxAlloc(reserve * sizeof(*data)));
    capacity = reserve;
    count = 0;
}

// Folded with FxArray<FxAnim::NamedValue>::Clear at 0x00A0CCF0.
template <> FxArray<FxLinkFn::Param>::~FxArray()
{
    FxLinkFn::Param *end = data + count;
    for (FxLinkFn::Param *element = data; element != end; ++element)
        if (element)
            element->name.~FxName();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// Folded with FxArray<FxAnim::NamedValue>::Reserve at 0x00A108E0.
template <> void FxArray<FxLinkFn::Param>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArray temp(n);
        while (temp.count < count)
        {
            const FxLinkFn::Param *source = data + temp.count;
            FxLinkFn::Param *destination = temp.data + temp.count;
            new (destination) FxLinkFn::Param(*source);
            ++temp.count;
        }
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
}

// Folded with FxArray<FxAnim::NamedValue>::PushBack at 0x00A109D0.
template <> void FxArray<FxLinkFn::Param>::PushBack(const FxLinkFn::Param &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.count < count)
        {
            const FxLinkFn::Param *source = data + temp.count;
            FxLinkFn::Param *destination = temp.data + temp.count;
            new (destination) FxLinkFn::Param(*source);
            ++temp.count;
        }
        CopyConstructNamedValue(reinterpret_cast<FxAnim::NamedValue *>(temp.data + temp.count),
                                reinterpret_cast<const FxAnim::NamedValue &>(value));
        ++temp.count;
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
    else
    {
        CopyConstructNamedValue(reinterpret_cast<FxAnim::NamedValue *>(data + count),
                                reinterpret_cast<const FxAnim::NamedValue &>(value));
        ++count;
    }
}

// FUNCTION: 0x00A133A0
template <> void FxArray<FxString>::DestroyRange(FxString *first, FxString *last)
{
    for (; first != last; first++)
    {
        if (first != 0)
        {
            first->~FxString();
        }
    }
}

// FUNCTION: 0x00A14BB0
void ConstructAtFxBone(FxBone *bone)
{
    new (bone) FxBone;
}

// FUNCTION: 0x00A14C00
template <> FxArray<FxBone>::~FxArray()
{
}

// FUNCTION: 0x00A14C60
template <> FxArchive &FxArray<FxBone>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned int version = 0;
        arc.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeArrayElement(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxBone *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxBone(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxBone *oldData = data;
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

// FUNCTION: 0x00A14DC0
template <> FxArray<FxBone>::FxArray(const FxArray &other) : FxArrayStorage<FxBone>(&other)
{
    while (count < other.count)
    {
        const FxBone *source = other.data + count;
        FxBone *destination = data + count;
        ::new (destination) FxBone(source);
        ++count;
    }
}

// FUNCTION: 0x00A14F20
template <> FxArray<FxBone> &FxArray<FxBone>::operator=(const FxArray &other)
{
    FxArray temporary(other);
    FxSwap(data, temporary.data);
    FxSwap(capacity, temporary.capacity);
    FxSwap(count, temporary.count);
    return *this;
}

// FUNCTION: 0x00A156C0
template <> FxArray<unsigned int>::FxArray(const FxArray &source)
{
    unsigned int length = source.count;
    unsigned int *storage;
    if (length == 0)
        storage = 0;
    else
        storage = static_cast<unsigned int *>(FxAlloc(length * sizeof(unsigned int)));
    data = storage;
    capacity = length;
    count = 0;
    while (count < source.count)
    {
        unsigned int *destination = data + count;
        if (destination)
            *destination = source.data[count];
        ++count;
    }
}

// FUNCTION: 0x00A157E0
template <> FxArray<char>::~FxArray()
{
    FxFree(data, capacity);
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A159B0
template <> FxArchive &FxArray<FxFaceGraphNode *>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 1700 && archive.IsLoading())
    {
        unsigned version = 0;
        archive.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned length = count;
    archive.operator<<(length);
    if (!WriteNodes(*this, archive, length))
    {
        unsigned initial = length;
        FxArray pending(initial);
        for (unsigned i = 0; i < length; ++i)
            FUN_00A11620(archive, pending.data[i]);
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        count = length;
    }
    return archive;
}

// FUNCTION: 0x00A15B00
template <> void FxArray<FxFaceGraphNodeGroup>::Reserve(unsigned length)
{
    if (length > capacity)
    {
        FxArray pending(length);
        while (pending.count < count)
        {
            FxFaceGraphNodeGroup *source = data + pending.count;
            FxFaceGraphNodeGroup *destination = pending.data + pending.count;
            new (destination) FxFaceGraphNodeGroup(*source);
            ++pending.count;
        }
        FxFaceGraphNodeGroup *old = data;
        data = pending.data;
        pending.data = old;
        unsigned oldCapacity = capacity;
        capacity = pending.capacity;
        pending.capacity = oldCapacity;
        unsigned oldCount = count;
        count = pending.count;
        pending.count = oldCount;
    }
}

void ConstructInternedNameEntry(FxUnknown_00A09060::Entry *storage, const FxUnknown_00A09060::Entry *source);

template <> __forceinline FxArray<FxUnknown_00A09060::Entry>::FxArray(unsigned length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxUnknown_00A09060::Entry *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

template <> __forceinline FxArray<FxUnknown_00A09060::Entry>::~FxArray()
{
    FxArray<FxUnknown_00A09060::Entry>::DestroyRange16(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

static __forceinline void PushBackHashEntry(FxArray<FxUnknown_00A09060::Entry> &array,
                                            const FxUnknown_00A09060::Entry &entry)
{
    if (array.count >= array.capacity)
    {
        unsigned length = array.capacity == 0 ? 1 : array.capacity * 2;
        FxArray<FxUnknown_00A09060::Entry> replacement(length);
        while (replacement.count < array.count)
        {
            ConstructInline(replacement.data + replacement.count, array.data[replacement.count]);
            ++replacement.count;
        }
        ConstructInternedNameEntry(replacement.data + replacement.count, &entry);
        ++replacement.count;
        FxSwap(array.data, replacement.data);
        FxSwap(array.capacity, replacement.capacity);
        FxSwap(array.count, replacement.count);
    }
    else
    {
        ConstructInternedNameEntry(array.data + array.count, &entry);
        ++array.count;
    }
}

// Appends an interned name entry. The executable folds this specialization
// with the corresponding graph hash bucket appends.
// FUNCTION: 0x00A15D40
template <> void FxArray<FxUnknown_00A09060::Entry>::PushBack(const FxUnknown_00A09060::Entry &entry)
{
    PushBackHashEntry(*this, entry);
}

// Folded with FxArray<FxUnknown_00A09060::Entry>::PushBack at 0x00A15D40.
void FxCompiledHashBucket::PushBack(const FxCompiledHashEntry &entry)
{
    PushBackHashEntry(*reinterpret_cast<FxArray<FxUnknown_00A09060::Entry> *>(this),
                      reinterpret_cast<const FxUnknown_00A09060::Entry &>(entry));
}

// Folded with FxArray<FxUnknown_00A09060::Entry>::PushBack at 0x00A15D40.
template <> void FxArray<FxFaceGraphNodeHashEntry>::PushBack(const FxFaceGraphNodeHashEntry &entry)
{
    PushBackHashEntry(*reinterpret_cast<FxArray<FxUnknown_00A09060::Entry> *>(this),
                      reinterpret_cast<const FxUnknown_00A09060::Entry &>(entry));
}

// Folded with the ClassVersion entry destruction loop at 0x00A1AB10.
template <>
void FxArray<FxUnknown_00A09060::Entry>::DestroyRange16(FxUnknown_00A09060::Entry *first,
                                                        FxUnknown_00A09060::Entry *end)
{
    for (; first != end; ++first)
        if (first)
            first->~Entry();
}

// FUNCTION: 0x00A187A0
FxArrayStorage<FxMasterBonePose>::~FxArrayStorage()
{
    FxMasterBonePose *end = data + count;
    for (FxMasterBonePose *pose = data; pose != end; ++pose)
        if (pose)
            pose->~FxMasterBonePose();
    FxFree(data, capacity * sizeof(FxMasterBonePose));
    data = 0;
    count = 0;
    capacity = 0;
}

// Appends a bone pose, growing and copying the backing storage when full.
// FUNCTION: 0x00A18930
template <> void FxArray<FxMasterBonePose>::PushBack(const FxMasterBonePose &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArrayStorage<FxMasterBonePose> replacement(newCapacity);
        while (replacement.count < count)
        {
            const FxMasterBonePose *source = data + replacement.count;
            FxMasterBonePose *destination = replacement.data + replacement.count;
            new (destination) FxMasterBonePose(source);
            ++replacement.count;
        }
        ConstructMasterBonePose(replacement.data + replacement.count, &value);
        ++replacement.count;
        FxSwap(data, replacement.data);
        FxSwap(capacity, replacement.capacity);
        FxSwap(count, replacement.count);
    }
    else
    {
        ConstructMasterBonePose(data + count, &value);
        ++count;
    }
}

// Serializes each pose's index and bone, replacing the array when loading.
// FUNCTION: 0x00A18AD0
template <> FxArchive &FxArray<FxMasterBonePose>::Serialize(FxArchive &archive)
{
    union {
        unsigned int version;
        unsigned int index;
        unsigned int capacity;
        unsigned short archiveVersion;
    } local;

    FxArchive *ar = &archive;
    if (ar->GetArchiveVersion() < 1700 && ar->IsLoading())
    {
        local.version = 0;
        ar->operator<<(local.archiveVersion);
    }

    unsigned length = count;
    ar->operator<<(length);
    unsigned offset = 0;
    if (ar->IsSaving())
    {
        for (local.index = 0; local.index < length; ++local.index, ++offset)
        {
            FxMasterBonePose *pose = data + offset;
            FxBone *bone = &pose->bone;
            FxArchive &stream = ar->operator<<(pose->index);
            bone->Serialize(stream);
        }
        return *ar;
    }

    {
        FxArrayStorage<FxMasterBonePose> replacement(length, local.capacity, offset);
        unsigned allocated = replacement.capacity;
        if (length > 0)
        {
            FxMasterBonePose *pose = replacement.data;
            for (unsigned i = 0; i < length; ++i, ++pose)
            {
                FUN_00A186E0(pose);
                FxArchive &stream = ar->operator<<(pose->index);
                pose->bone.Serialize(stream);
            }
            allocated = local.capacity;
        }

        FxMasterBonePose *oldData = data;
        static_cast<FxMasterBonePose *volatile &>(data) = replacement.data;
        static_cast<FxMasterBonePose *volatile &>(replacement.data) = oldData;
        unsigned oldCapacity = capacity;
        static_cast<unsigned volatile &>(capacity) = allocated;
        static_cast<unsigned volatile &>(replacement.capacity) = oldCapacity;
        unsigned oldCount = count;
        static_cast<unsigned volatile &>(replacement.count) = oldCount;
        count = length;
    }
    return *ar;
}

// Copies an array of bone poses.
// FUNCTION: 0x00A18C50
template <> FxArray<FxMasterBonePose>::FxArray(const FxArray &other) : FxArrayStorage<FxMasterBonePose>(&other)
{
    while (count < other.count)
    {
        const FxMasterBonePose *source = other.data + count;
        FxMasterBonePose *destination = data + count;
        new (destination) FxMasterBonePose(source);
        ++count;
    }
}

// FUNCTION: 0x00A194B0
template <> void FxArray<FxMasterBoneListEntry>::Clear()
{
    DestroyMasterBoneEntries(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A194F0
template <> void FxArray<FxMasterBoneListEntry>::Reserve(unsigned int n)
{
    if (n > capacity)
    {
        FxArray pending(n);
        while (pending.count < count)
        {
            const FxMasterBoneListEntry *source = data + pending.count;
            FxMasterBoneListEntry *destination = pending.data + pending.count;
            new (destination) FxMasterBoneListEntry(*source);
            ++pending.count;
        }
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
}

// FUNCTION: 0x00A195D0
template <> void FxArray<FxMasterBoneListEntry>::PushBack(const FxMasterBoneListEntry &value)
{
    if (count >= capacity)
    {
        unsigned int n = capacity == 0 ? 1 : capacity * 2;
        FxArray pending(n);
        while (pending.count < count)
        {
            const FxMasterBoneListEntry *source = data + pending.count;
            FxMasterBoneListEntry *destination = pending.data + pending.count;
            new (destination) FxMasterBoneListEntry(*source);
            ++pending.count;
        }
        CopyConstructMasterBoneEntry(pending.data + pending.count, &value);
        ++pending.count;
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
    else
    {
        CopyConstructMasterBoneEntry(data + count, &value);
        ++count;
    }
}

template <class T> static __forceinline T ReplaceArrayValue(T &destination, T value)
{
    T previous = destination;
    destination = value;
    return previous;
}

// FUNCTION: 0x00A19710
template <> FxArchive &FxArray<FxMasterBoneListEntry>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 0x6a4 && archive.IsLoading())
    {
        unsigned short version = 0;
        archive.operator<<(version);
    }
    unsigned int length = count;
    archive.operator<<(length);
    bool saving = archive.mode == 4 || archive.mode == 2 || archive.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            FUN_00A192E0(archive, data[i]);
    }
    if (!saving)
    {
        unsigned int allocated = length;
        FxArray replacement(allocated);
        for (unsigned int i = 0; i < length; ++i)
        {
            FUN_00A193F0(replacement.data + i);
            FUN_00A192E0(archive, replacement.data[i]);
        }
        replacement.data = ReplaceArrayValue(data, replacement.data);
        replacement.capacity = ReplaceArrayValue(capacity, allocated);
        replacement.count = ReplaceArrayValue(count, length);
    }
    return archive;
}

// FUNCTION: 0x00A1AB10
void FUN_00A1AB10(FxArchive::ClassVersion *first, FxArchive::ClassVersion *end)
{
    for (; first != end; ++first)
        if (first)
            first->~ClassVersion();
}

// FUNCTION: 0x00A1ACD0
template <> void FxArray<FxCompiledFaceGraphLink>::PushBack(const FxCompiledFaceGraphLink &value)
{
    if (count >= capacity)
    {
        unsigned length;
        if (!capacity)
            length = 1;
        else
            length = capacity * 2;
        FxArrayStorage<FxCompiledFaceGraphLink> replacement(length);
        while (replacement.count < count)
        {
            const FxCompiledFaceGraphLink *source = data + replacement.count;
            FxCompiledFaceGraphLink *destination = replacement.data + replacement.count;
            new (destination) FxCompiledFaceGraphLink(*source);
            ++replacement.count;
        }
        FUN_00A1AA50(replacement.data + replacement.count, &value);
        // Keep the capacity reload ahead of the pointer store.
        FxCompiledFaceGraphLink *oldData = data;
        _ReadWriteBarrier();
        data = replacement.data;
        replacement.data = oldData;
        unsigned oldCapacity = capacity;
        capacity = replacement.capacity;
        replacement.capacity = oldCapacity;
        _ReadWriteBarrier();
        unsigned oldCount = count;
        count = replacement.count + 1;
        replacement.count = oldCount;
    }
    else
    {
        FUN_00A1AA50(data + count, &value);
        ++count;
    }
}

// FUNCTION: 0x00A1AE20
template <> FxArchive &FxArray<FxCompiledFaceGraphLink>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 1700 && archive.IsLoading())
    {
        unsigned int version = 0;
        archive.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    archive.operator<<(length);
    bool saving = archive.mode == 4 || archive.mode == 2 || archive.mode == 3;
    if (saving)
    {
        for (unsigned i = 0; i < length; ++i)
            FUN_00A1A880(archive, data[i]);
    }
    else
    {
        typedef FxArrayStorage<FxCompiledFaceGraphLink> Storage;
        Storage pending(length, Storage::storeImmediately);
        for (unsigned i = 0; i < length; ++i)
        {
            FUN_00A1AAB0(pending.data + i);
            FUN_00A1A880(archive, pending.data[i]);
        }
        pending.count = length;
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
    return archive;
}

// FUNCTION: 0x00A1B180
template <>
FxArray<FxCompiledFaceGraphLink>::FxArray(const FxArray &other) : FxArrayStorage<FxCompiledFaceGraphLink>(other.count)
{
    while (count < other.count)
    {
        const FxCompiledFaceGraphLink *source = other.data + count;
        FxCompiledFaceGraphLink *destination = data + count;
        new (destination) FxCompiledFaceGraphLink(*source);
        ++count;
    }
}

// FUNCTION: 0x00A1B250
template <> void FxArray<FxCompiledFaceGraphLink>::Clear()
{
    FUN_00A1AB80(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A1BA10
template <> FxArray<FxCompiledFaceGraphNode>::~FxArray()
{
    FxCompiledFaceGraphNode *node = data;
    FxCompiledFaceGraphNode *end = node + count;
    while (node != end)
    {
        if (node)
            node->~FxCompiledFaceGraphNode();
        ++node;
    }
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}
// FUNCTION: 0x00A1BA70
template <> void FxArray<FxCompiledFaceGraphNode>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArray temp(n);
        while (temp.count < count)
        {
            const FxCompiledFaceGraphNode *source = data + temp.count;
            FxCompiledFaceGraphNode *destination = temp.data + temp.count;
            new (destination) FxCompiledFaceGraphNode(*source);
            ++temp.count;
        }
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
}

// FUNCTION: 0x00A1BB60
template <> void FxArray<FxCompiledFaceGraphNode>::PushBack(const FxCompiledFaceGraphNode &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.count < count)
        {
            const FxCompiledFaceGraphNode *source = data + temp.count;
            FxCompiledFaceGraphNode *destination = temp.data + temp.count;
            new (destination) FxCompiledFaceGraphNode(*source);
            ++temp.count;
        }
        FUN_00A1B970(temp.data + temp.count, value);
        ++temp.count;
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
    else
    {
        FUN_00A1B970(data + count, value);
        ++count;
    }
}

// FUNCTION: 0x00A1BCA0
template <> FxArchive &FxArray<FxCompiledFaceGraphNode>::Serialize(FxArchive &ar)
{
    if (ar.GetArchiveVersion() < 1700 && (ar.mode == 0 || ar.mode == 1))
    {
        unsigned version = 0;
        ar.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned length = count;
    ar.operator<<(length);
    bool saving = ar.mode == 4 || ar.mode == 2 || ar.mode == 3;
    if (saving)
    {
        for (unsigned i = 0; i < length; ++i)
            FUN_00A1B870(ar, data[i]);
    }
    if (!saving)
    {
        FxArray tmp(length);
        if (length > 0)
        {
            FxCompiledFaceGraphNode *key = tmp.data;
            unsigned i = 0;
            do
            {
                FUN_00A1B9C0(key);
                FUN_00A1B870(ar, *key);
                ++i;
                ++key;
            } while (i < length);
        }
        FxCompiledFaceGraphNode *oldData = data;
        _WriteBarrier();
        data = tmp.data;
        _WriteBarrier();
        tmp.data = oldData;
        FxSwap(capacity, tmp.capacity);
        unsigned oldCount = count;
        count = length;
        tmp.count = oldCount;
    }
    return ar;
}

} // namespace Face
} // namespace OC3Ent
