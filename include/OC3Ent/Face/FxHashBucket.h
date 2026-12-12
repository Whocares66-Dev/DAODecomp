#pragma once
#include "OC3Ent/Face/FxArray.h"
#include <new>

namespace OC3Ent
{
namespace Face
{
template <class T> __forceinline void ConstructInline(T *destination, const T &source)
{
    new (destination) T(&source);
}

// Temporary storage owns the entries copied so far, then the old bucket after the swap.
template <class T> struct FxHashBucketStorage : FxArrayFields<T>
{
    explicit __forceinline FxHashBucketStorage(unsigned length)
    {
        if (length == 0)
            data = 0;
        else
            data = static_cast<T *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }

    __forceinline ~FxHashBucketStorage()
    {
        FxArray<T>::DestroyRange16(data, data + count);
        FxFree(data, capacity * sizeof(*data));
        data = 0;
        count = 0;
        capacity = 0;
    }
};

// The append copy uses the out-of-line string buffer copy (0x00A09100).
// Copies of existing entries during growth use the inline string copy instead.
template <class T> inline __declspec(noinline) void ConstructInternedNameEntry(T *storage, const T *source)
{
    new (storage) T(*source);
}

template <class T> __forceinline void PushBackHashEntry(FxArrayFields<T> &array, const T &entry)
{
    if (array.count >= array.capacity)
    {
        unsigned length = array.capacity == 0 ? 1 : array.capacity * 2;
        FxHashBucketStorage<T> replacement(length);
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

} // namespace Face
} // namespace OC3Ent
