#pragma once
#include "dao_vc8_intrin.h"
#include "OC3Ent/Face/FxString.h"
// OC3Ent::Face::FxArray<T>: FaceFX's growable array, 12 bytes whatever T is, no
// virtuals. Proven by the exe:
//   +0 data pointer, +4 capacity (in elements), +8 count: the push_back at
//   0x00A0E430 (FxArray<4-byte element>) tests count (+8) against capacity
//   (+4), grows to max(1, 2*capacity) elements by FxAlloc (0x00A08AC0), copies
//   the old elements, frees the old block with FxFree(data, capacity *
//   sizeof(T)) (0x00A085C0); the destructor 0x00A157E0 frees (data, capacity)
//   and zeroes all three words.
// Instantiations seen in the exe (element stride, from the destroy loops): 1
// (the byte arrays inside FxString),
//   4 (pointers, FxName, dwords), 8 (name + float pair), 12 (FxString, 12-byte
//   records), 0x14, 0x20 (FxAnimCurve), 0x24 (FxFaceGraphNodeLink), 0x30
//   (FxBone), 0x54 (FxAnim), 0x20 (FxFaceGraphNodeUserProperty).
namespace OC3Ent
{
namespace Face
{
class FxArchive;
void *__cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void *, unsigned int);
class FxString;
template <class T> struct FxArrayFields
{
    T *data;               // +0x0
    unsigned int capacity; // +0x4 elements allocated
    unsigned int count;    // +0x8 elements in use
};

template <class T> struct FxArrayStorage : public FxArrayFields<T>
{
    __forceinline FxArrayStorage()
    {
    }
    explicit FxArrayStorage(unsigned length);
    explicit FxArrayStorage(const FxArrayFields<T> *source);
    __forceinline ~FxArrayStorage()
    {
    }
};

struct FxChannelNodeState;

template <> struct FxArrayStorage<FxChannelNodeState> : public FxArrayFields<FxChannelNodeState>
{
};

template <> struct FxArrayStorage<FxString> : public FxArrayFields<FxString>
{
    __forceinline FxArrayStorage()
    {
    }
    explicit __forceinline FxArrayStorage(unsigned length)
    {
        if (length == 0)
            data = 0;
        else
            data = static_cast<FxString *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }
    explicit __forceinline FxArrayStorage(const FxArrayFields<FxString> *source)
    {
        unsigned length = source->count;
        FxString *buffer;
        if (length == 0)
            buffer = 0;
        else
            buffer = static_cast<FxString *>(FxAlloc(length * sizeof(*data)));
        data = buffer;
        capacity = length;
        count = 0;
    }
    inline ~FxArrayStorage();
};

template <class T> class FxArray : public FxArrayStorage<T>
{
  public:
    static void DestroyRange(T *first, T *last);
    static void DestroyRange16(T *first, T *last);
    enum DefaultConstruct
    {
        defaultConstruct
    };
    // Inlined: FxActor::FxActor 0x00A0AF20 zeroes +0x606C..+0x6074.
    // The default-argument constructor also gives VC8's 11-byte void default
    // constructor closure (0x00A09440) used by __ehvec_ctor for bucket arrays.
    explicit FxArray(DefaultConstruct = defaultConstruct)
    {
        data = 0;
        capacity = 0;
        count = 0;
    }
    // Inlined: zeroed, then the requested size reserved; a constant 0 allocates
    // nothing but leaves the exception frame the allocation needed
    // (FxAnimGroup::FxAnimGroup 0x00A0CC80).
    explicit FxArray(unsigned int reserve)
    {
        data = 0;
        capacity = 0;
        count = 0;
        if (reserve)
            Reserve(reserve);
    }
    __forceinline FxArray(T *storage, unsigned int reserved, unsigned int length)
    {
        data = storage;
        capacity = reserved;
        count = length;
    }
    __forceinline FxArray(unsigned n, unsigned &savedCapacity, unsigned emptyCapacity)
    {
        const unsigned reserved = n ? n : emptyCapacity;
        savedCapacity = reserved;
        if (!n)
            static_cast<T *volatile &>(data) = 0;
        else
            static_cast<T *volatile &>(data) = static_cast<T *>(FxAlloc(n * sizeof(T)));
        capacity = reserved;
        count = 0;
    }

    __forceinline unsigned Length() const
    {
        return count;
    }
    __forceinline const T &Back() const
    {
        return data[count - 1];
    }
    __forceinline T &operator[](unsigned index)
    {
        return data[index];
    }

    void Reserve(unsigned int count);
    void Clear();
    void PushBack(const T &value);
    int FindText(FxString &value);            // FxArray<FxArchive::NameEntry> 0x00A0E9D0
    FxArray &operator=(const FxArray &other); // FxArray<FxAnim> 0x00A0D770
    FxArray(const FxArray &other);            // FxArray<FxAnim> 0x00A0D6C0
    ~FxArray();                               // 0x00A157E0 (one instantiation; the others are separate copies;
                                              // FxArray<FxAnimGroup> 0x00A0A240)
    void Remove(unsigned int index);          // FxArray<FxAnimGroup> 0x00A0A120
    FxArchive &Serialize(FxArchive &arc);     // FxArray<FxAnimGroup> 0x00A0A390

  private:
    FxArray *InitializeCopy(const FxArray &other); // FxArray<float> 0x00A12EE0

    enum ReserveStorage
    {
        reserveStorage
    };
    FxArray(const unsigned int &length, ReserveStorage);
};

// Link copies inline this constructor and initialize the parameter storage out of line.
template <> __forceinline FxArray<float>::FxArray(const FxArray &other)
{
    InitializeCopy(other);
}

// Storage for length elements (none for zero).
template <class T> __forceinline T *AllocateArrayStorage(unsigned int length)
{
    return length == 0 ? 0 : static_cast<T *>(FxAlloc(length * sizeof(T)));
}

class FxFaceGraphNode;

// The word arrays (dwords, floats, node pointers): freed as (data, capacity * 4).
template <> inline FxArray<unsigned int>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> inline FxArray<float>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> inline FxArray<FxFaceGraphNode *>::FxArray(unsigned int length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxFaceGraphNode **>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

template <> inline FxArray<FxFaceGraphNode *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// Grows an array of words (pointers, dwords) by copying them into new storage.
template <class T> __forceinline void ReserveWordArray(FxArray<T> &array, unsigned length)
{
    if (length > array.capacity)
    {
        FxArrayStorage<T> temp;
        if (!length)
            temp.data = 0;
        else
            temp.data = static_cast<T *>(FxAlloc(length * sizeof(T)));
        temp.capacity = length;
        for (temp.count = 0; temp.count < array.count; ++temp.count)
        {
            T *destination = temp.data + temp.count;
            if (destination)
                *destination = array.data[temp.count];
        }
        FxSwap(array.data, temp.data);
        FxSwap(array.capacity, temp.capacity);
        FxSwap(array.count, temp.count);
        FxFree(temp.data, temp.capacity * sizeof(T));
    }
}

// An array element's own serializer (the arrays of serializable objects).
template <class T> __forceinline void SerializeArrayElement(T *element, FxArchive &archive)
{
    element->Serialize(archive);
}

// Appends to an array of words (pointers, dwords), doubling its storage when full.
template <class T> __forceinline void FxPushBackPointer(FxArray<T> &array, const T &value)
{
    if (array.count >= array.capacity)
    {
        FxArrayStorage<T> temp;
        if (array.capacity == 0)
            temp.capacity = 1;
        else
            temp.capacity = array.capacity * 2;
        if (!temp.capacity)
            temp.data = 0;
        else
            temp.data = static_cast<T *>(FxAlloc(temp.capacity * sizeof(T)));
        for (temp.count = 0; temp.count < array.count; ++temp.count)
        {
            T *destination = temp.data + temp.count;
            if (destination)
                *destination = array.data[temp.count];
        }
        T *destination = temp.data + temp.count;
        if (destination)
            *destination = value;
        ++temp.count;
        FxSwap(array.data, temp.data);
        FxSwap(array.capacity, temp.capacity);
        FxSwap(array.count, temp.count);
        FxFree(temp.data, temp.capacity * sizeof(T));
    }
    else
    {
        T *destination = array.data + array.count;
        if (destination)
            *destination = value;
        ++array.count;
    }
}

// The node-pointer array's growth members, one out-of-line copy each (0x00A10B20, 0x00A0E430).
template <> inline __declspec(noinline) void FxArray<FxFaceGraphNode *>::Reserve(unsigned int length)
{
    ReserveWordArray(*this, length);
}

template <> inline __declspec(noinline) void FxArray<FxFaceGraphNode *>::PushBack(FxFaceGraphNode *const &value)
{
    FxPushBackPointer(*this, value);
}

__forceinline FxArrayStorage<FxString>::~FxArrayStorage()
{
    FxArray<FxString>::DestroyRange(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}
} // namespace Face
} // namespace OC3Ent

// Free functions defined in FxArray.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxBone;
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void ConstructAtFxBone(FxBone *);
} // namespace Face
} // namespace OC3Ent
