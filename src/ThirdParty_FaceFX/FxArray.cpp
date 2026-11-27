#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include <new>

bool FUN_00A08D30(OC3Ent::Face::FxString& lhs, OC3Ent::Face::FxString& rhs);

namespace OC3Ent {
namespace Face {

template<> __forceinline FxArray<FxAnim::NamedValue>::FxArray(unsigned int reserve)
{
    if (reserve == 0)
        data = 0;
    else
        data = static_cast<FxAnim::NamedValue*>(FxAlloc(reserve * sizeof(*data)));
    capacity = reserve;
    count = 0;
}


void FUN_00A1AB10(FxArchive::ClassVersion* first, FxArchive::ClassVersion* end);

// FUNCTION: 0x00A09450
template<>
FxArray<FxArchive::ClassVersion>::~FxArray()
{
    FUN_00A1AB10(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0A120
template<>
void FxArray<FxAnimGroup>::Remove(unsigned int index)
{
    FxAnimGroup* current = data + index;
    while (current != data + count - 1) {
        *current = current[1];
        ++current;
    }
    --count;
    FxAnimGroup* last = data + count;
    if (last)
        last->~FxAnimGroup();
    memset(data + count, 0, sizeof(*last));
}

// FUNCTION: 0x00A0A240
template<>
void FxArray<FxAnimGroup>::Clear()
{
    FxAnimGroup* end = data + count;
    for (FxAnimGroup* element = data; element != end; ++element)
        if (element)
            element->~FxAnimGroup();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0A5F0
template<>
FxArray<FxAnimGroup>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A0BF90
template<>
void FxArray<FxChannelNodeState>::Clear()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0C740
void ConstructAtFxAnimCurve(FxAnimCurve* curve)
{
    new (curve) FxAnimCurve;
}

// FUNCTION: 0x00A0C8B0
void ConstructAtFxName(FxName* name)
{
    new (name) FxName;
}

// FUNCTION: 0x00A0C980
template<>
void FxArray<FxAnim>::Clear()
{
    FxAnim* end = data + count;
    for (FxAnim* element = data; element != end; ++element)
        if (element)
            element->~FxAnim();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0CBF0
template<>
void FxArray<FxClass*>::Clear()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0CCF0
template<>
void FxArray<FxAnim::NamedValue>::Clear()
{
    FxAnim::NamedValue* end = data + count;
    for (FxAnim::NamedValue* element = data; element != end; ++element)
        if (element)
            element->name.~FxName();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0D010
template<>
inline FxArray<FxAnim::NamedValue>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A0D770
template<>
FxArray<FxAnim>& FxArray<FxAnim>::operator=(const FxArray& other)
{
    FxArray replacement(other);
    FxSwap(data, replacement.data);
    FxSwap(capacity, replacement.capacity);
    FxSwap(count, replacement.count);
    return *this;
}

// FUNCTION: 0x00A0E430
template<> void FxArray<FxClass*>::PushBack(FxClass* const& value) {
    if (count >= capacity) {
        struct Growth { FxClass** data; unsigned int capacity, count; } temp;
        if (capacity == 0) temp.capacity = 1;
        else {
            temp.capacity = capacity * 2;
            if (!temp.capacity) {
                temp.data = 0;
                goto copyElements;
            }
        }
        temp.data = (FxClass**)FxAlloc(temp.capacity * 4);
copyElements:
        temp.count = 0;
        for (; temp.count < count; ++temp.count) {
            FxClass** dest = temp.data + temp.count;
            if (dest) *dest = data[temp.count];
        }
        FxClass** dest = temp.data + temp.count;
        if (dest) *dest = value;
        FxClass** old = data;
        data = temp.data;
        unsigned oldCapacity = capacity;
        (volatile unsigned&)capacity = temp.capacity;
        (volatile unsigned&)count = temp.count + 1;
        FxFree(old, oldCapacity * 4);
    } else {
        FxClass** p = data + count;
        if (p) *p = value;
        ++count;
    }
}

// FUNCTION: 0x00A0E920
void CopyConstructAtFxFaceGraphNodeUserProperty(FxFaceGraphNodeUserProperty* object,
                                               const FxFaceGraphNodeUserProperty& value)
{
    new (object) FxFaceGraphNodeUserProperty(value);
}

// FUNCTION: 0x00A0E9D0
template<>
int FxArray<FxArchive::NameEntry>::FindText(FxString& value)
{
    unsigned int length = count;
    unsigned int index = 0;
    if (length > 0) {
        do {
            FxArchive::NameEntry& entry = data[index];
            if (FUN_00A08D30(entry.text, value))
                return index;
            ++index;
        } while (index < length);
    }
    return -1;
}

// FUNCTION: 0x00A0EAB0
template<>
void FxArray<FxArchive::NameEntry>::Clear()
{
    FxArchive::NameEntry* end = data + count;
    for (FxArchive::NameEntry* entry = data; entry != end; ++entry)
        if (entry)
            entry->~NameEntry();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0F000
template<>
FxArray<FxArchive::NameEntry>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A10880
void CopyConstructNamedValue(FxAnim::NamedValue* destination, const FxAnim::NamedValue& source)
{
    new (destination) FxAnim::NamedValue(source);
}

// FUNCTION: 0x00A108E0
template<> void FxArray<FxAnim::NamedValue>::Reserve(unsigned n) {
    if (n > capacity) {
        FxArray temp(n);
        while (temp.count < count) {
            const FxAnim::NamedValue* source = data + temp.count;
            FxAnim::NamedValue* destination = temp.data + temp.count;
            new (destination) FxAnim::NamedValue(*source);
            ++temp.count;
        }
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
}

// FUNCTION: 0x00A109D0
template<> void FxArray<FxAnim::NamedValue>::PushBack(const FxAnim::NamedValue& value) {
    if (count >= capacity) {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.count < count) {
            const FxAnim::NamedValue* source = data + temp.count;
            FxAnim::NamedValue* destination = temp.data + temp.count;
            new (destination) FxAnim::NamedValue(*source);
            ++temp.count;
        }
        CopyConstructNamedValue(temp.data + temp.count, value);
        ++temp.count;
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    } else {
        CopyConstructNamedValue(data + count, value);
        ++count;
    }
}

// FUNCTION: 0x00A133A0
void FUN_00A133A0(OC3Ent::Face::FxString* first, OC3Ent::Face::FxString* last) {
    for (; first != last; first++) {
        if (first != 0) {
            first->~FxString();
        }
    }
}

// FUNCTION: 0x00A14C00
template<>
FxArray<FxBone>::~FxArray()
{
    FxBone* end = data + count;
    for (FxBone* bone = data; bone != end; ++bone)
        if (bone)
            bone->~FxBone();
    FxFree(data, capacity * sizeof(FxBone));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A14F20
template<>
FxArray<FxBone>& FxArray<FxBone>::operator=(const FxArray& other)
{
    FxArray temporary(other);
    FxSwap(data, temporary.data);
    FxSwap(capacity, temporary.capacity);
    FxSwap(count, temporary.count);
    return *this;
}

// FUNCTION: 0x00A156C0
template<>
FxArray<unsigned int>::FxArray(const FxArray& source)
{
    unsigned int length = source.count;
    unsigned int* storage;
    if (length == 0)
        storage = 0;
    else
        storage = static_cast<unsigned int*>(FxAlloc(length * sizeof(unsigned int)));
    data = storage;
    capacity = length;
    count = 0;
    while (count < source.count) {
        unsigned int* destination = data + count;
        if (destination)
            *destination = source.data[count];
        ++count;
    }
}

// FUNCTION: 0x00A1AB10
void FUN_00A1AB10(FxArchive::ClassVersion* first, FxArchive::ClassVersion* end)
{
    for (; first != end; ++first)
        if (first)
            first->~ClassVersion();
}

// FUNCTION: 0x00A1BA10
template<>
FxArray<FxCompiledFaceGraphNode>::~FxArray()
{
    FxCompiledFaceGraphNode* node = data;
    FxCompiledFaceGraphNode* end = node + count;
    while (node != end) {
        if (node)
            node->~FxCompiledFaceGraphNode();
        ++node;
    }
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

}
}
