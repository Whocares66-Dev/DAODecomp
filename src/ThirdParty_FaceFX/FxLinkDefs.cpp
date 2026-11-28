#include <intrin.h>
// FxArray<T>::Reserve for the element types whose growth no matched function
// defines: the units that construct these arrays with a reserved length call
// it. Each moves the elements into a block of the new capacity: copy-construct
// them there, destroy the old ones, free the old block with its size.
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxMasterBoneListEntry.h"
#include <new>

namespace OC3Ent
{
namespace Face
{

template <class T> static __forceinline T *AllocateElements(unsigned int length)
{
    return length == 0 ? 0 : static_cast<T *>(FxAlloc(length * sizeof(T)));
}

// Plain elements (pointers, floats): copied, nothing to destroy.
template <class T> static void ReserveWords(FxArray<T> &array, unsigned int length)
{
    if (length > array.capacity)
    {
        T *storage = AllocateElements<T>(length);
        for (unsigned int i = 0; i < array.count; ++i)
            storage[i] = array.data[i];
        T *oldData = array.data;
        unsigned int oldCapacity = array.capacity;
        array.data = storage;
        array.capacity = length;
        FxFree(oldData, oldCapacity * sizeof(T));
    }
}

// Elements with a copy constructor and a virtual destructor.
template <class T> static void ReserveObjects(FxArray<T> &array, unsigned int length)
{
    if (length > array.capacity)
    {
        T *storage = AllocateElements<T>(length);
        for (unsigned int i = 0; i < array.count; ++i)
            new (storage + i) T(array.data[i]);
        T *oldData = array.data;
        unsigned int oldCapacity = array.capacity;
        array.data = storage;
        array.capacity = length;
        T *end = oldData + array.count;
        for (T *element = oldData; element != end; ++element)
            element->~T();
        FxFree(oldData, oldCapacity * sizeof(T));
    }
}

template <> void FxArray<FxArchive *>::Reserve(unsigned int length)
{
    ReserveWords(*this, length);
}

template <> void FxArray<float>::Reserve(unsigned int length)
{
    ReserveWords(*this, length);
}

template <> void FxArray<FxAnim>::Reserve(unsigned int length)
{
    if (length > capacity)
    {
        FxAnim *storage = AllocateElements<FxAnim>(length);
        for (unsigned int i = 0; i < count; ++i)
            new (storage + i) FxAnim(data[i]);
        FxAnim *oldData = data;
        unsigned int oldCapacity = capacity;
        data = storage;
        capacity = length;
        FxAnim *end = oldData + count;
        for (FxAnim *element = oldData; element != end; ++element)
            element->~FxAnim();
        FxFree(oldData, oldCapacity * sizeof(FxAnim));
    }
}

template <> void FxArray<FxBone>::Reserve(unsigned int length)
{
    ReserveObjects(*this, length);
}

template <> __forceinline FxArray<FxMasterBonePose>::FxArray(unsigned length)
{
    if (!length)
        static_cast<FxMasterBonePose *volatile &>(data) = 0;
    else
        static_cast<FxMasterBonePose *volatile &>(data) =
            static_cast<FxMasterBonePose *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

// FUNCTION: 0x00A187F0
template <> void FxArray<FxMasterBonePose>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArray temp(n);
        unsigned i = temp.count;
        while (i < count)
        {
            const FxMasterBonePose *source = data + i;
            FxMasterBonePose *dest = temp.data + i;
            new (dest) FxMasterBonePose(source);
            temp.count = i + 1;
            i = temp.count;
        }

        FxMasterBonePose *oldData = data;
        data = temp.data;
        temp.data = oldData;
        _ReadWriteBarrier();
        unsigned oldCapacity = capacity;
        static_cast<volatile unsigned &>(capacity) = n;
        static_cast<volatile unsigned &>(temp.capacity) = oldCapacity;
        unsigned oldSize = count;
        count = i;
        temp.count = oldSize;
    }
}

// The links' parameter arrays are destroyed by the range helper the exe's
// FxArray<FxCompiledFaceGraphLink>::Clear calls (0x00A1AB80).
template <> void FxArray<FxCompiledFaceGraphLink>::Reserve(unsigned int length)
{
    if (length > capacity)
    {
        FxCompiledFaceGraphLink *storage = AllocateElements<FxCompiledFaceGraphLink>(length);
        for (unsigned int i = 0; i < count; ++i)
            new (storage + i) FxCompiledFaceGraphLink(data[i]);
        FxCompiledFaceGraphLink *oldData = data;
        unsigned int oldCapacity = capacity;
        data = storage;
        capacity = length;
        FUN_00A1AB80(oldData, oldData + count);
        FxFree(oldData, oldCapacity * sizeof(FxCompiledFaceGraphLink));
    }
}

} // namespace Face
} // namespace OC3Ent
