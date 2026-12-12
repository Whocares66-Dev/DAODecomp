#pragma once
#include "dao_vc8_intrin.h"
#include "OC3Ent/Face/FxString.h"
// OC3Ent::Face::FxArray<T>: FaceFX's growable array, 12 bytes whatever T is, no
// virtuals. Proven by the exe:
//   +0 data pointer, +4 capacity (in elements), +8 count: the push_back at
//   0x00A0E430 (FxArray<4-byte element>) tests count (+8) against capacity
//   (+4), grows to max(1, 2*capacity) elements by FxAlloc (0x00A08AC0), copies
//   the old elements, frees the old block with FxFree(data, capacity *
//   sizeof(T)) (0x00A085C0).
// Instantiations seen in the exe (element stride, from the destroy loops): 1
// (the byte arrays inside FxString),
//   4 (pointers, FxName, dwords), 8 (name + float pair), 12 (FxString, 12-byte
//   records), 0x14, 0x20 (FxAnimCurve), 0x24 (FxFaceGraphNodeLink), 0x30
//   (FxBone), 0x54 (FxAnim), 0x20 (FxFaceGraphNodeUserProperty).
namespace OC3Ent
{
namespace Face
{
// Storage for length elements (none for zero).
template <class T> inline T *AllocateArrayStorage(unsigned int length)
{
    return length == 0 ? 0 : static_cast<T *>(FxAlloc(length * sizeof(T)));
}

template <class T> struct FxArrayFields
{
    T *data;               // +0x0
    unsigned int capacity; // +0x4 elements allocated
    unsigned int count;    // +0x8 elements in use

    void Initialize(unsigned int length)
    {
        if (!length)
            data = 0;
        else
            data = static_cast<T *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }

    // For pointer and scalar arrays with space for the next element.
    void AppendWord(const T &value)
    {
        T *destination = data + count;
        if (destination)
            *destination = value;
        ++count;
    }

    void Swap(FxArrayFields &other)
    {
        FxSwap(data, other.data);
        FxSwap(capacity, other.capacity);
        FxSwap(count, other.count);
    }

    void ReleaseStorage()
    {
        FxFree(data, capacity * sizeof(*data));
        data = 0;
        count = 0;
        capacity = 0;
    }
};

template <class T> struct FxArrayStorage : public FxArrayFields<T>
{
    FxArrayStorage()
    {
    }
    explicit FxArrayStorage(unsigned length);
    explicit FxArrayStorage(const FxArrayFields<T> *source);
    ~FxArrayStorage()
    {
    }
};

struct FxChannelNodeState;

template <> struct FxArrayStorage<FxChannelNodeState> : public FxArrayFields<FxChannelNodeState>
{
};

template <> struct FxArrayStorage<FxString> : public FxArrayFields<FxString>
{
    FxArrayStorage()
    {
    }
    explicit FxArrayStorage(unsigned length)
    {
        Initialize(length);
    }
    explicit FxArrayStorage(const FxArrayFields<FxString> *source)
    {
        unsigned length = source->count;
        data = AllocateArrayStorage<FxString>(length);
        capacity = length;
        count = 0;
    }
    inline ~FxArrayStorage();
};

template <class T> class FxArray : public FxArrayStorage<T>
{
  public:
    static void DestroyRange(T *first, T *last);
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

    unsigned Length() const
    {
        return count;
    }
    const T &Back() const
    {
        return data[count - 1];
    }
    T &operator[](unsigned index)
    {
        return data[index];
    }

    void Reserve(unsigned int count);
    void Clear();
    void PushBack(const T &value);
    int FindText(FxString &value);            // FxArray<FxArchive::NameEntry> 0x00A0E9D0
    FxArray &operator=(const FxArray &other); // FxArray<FxAnim> 0x00A0D770
    FxArray(const FxArray &other);            // FxArray<FxAnim> 0x00A0D6C0
    ~FxArray();                               // FxArray<FxAnimGroup> 0x00A0A5F0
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

// FxString advances by 12 bytes at 0x00A133A0. The 16-byte entries fold at 0x00A1AB10.
template <class T> void FxArray<T>::DestroyRange(T *first, T *last)
{
    for (; first != last; ++first)
        if (first)
            first->~T();
}

// Link copies inline this constructor and initialize the parameter storage out of line.
template <> inline FxArray<float>::FxArray(const FxArray &other)
{
    InitializeCopy(other);
}

class FxFaceGraphNode;

// The word arrays (dwords, floats, node pointers): freed as (data, capacity * 4).
template <> inline FxArray<unsigned int>::~FxArray()
{
    ReleaseStorage();
}

template <> inline FxArray<float>::~FxArray()
{
    ReleaseStorage();
}

template <> inline FxArray<FxFaceGraphNode *>::FxArray(unsigned int length)
{
    Initialize(length);
}

template <> inline FxArray<FxFaceGraphNode *>::~FxArray()
{
    ReleaseStorage();
}

// Grows an array of words (pointers, dwords) by copying them into new storage.
template <class T> __forceinline void ReserveWordArray(FxArray<T> &array, unsigned length)
{
    if (length > array.capacity)
    {
        FxArrayStorage<T> temp;
        temp.Initialize(length);
        while (temp.count < array.count)
            temp.AppendWord(array.data[temp.count]);
        array.Swap(temp);
        temp.ReleaseStorage();
    }
}

// An array element's own serializer (the arrays of serializable objects).
template <class T> inline void SerializeArrayElement(T *element, FxArchive &archive)
{
    element->Serialize(archive);
}

// Appends to an array of words (pointers, dwords), doubling its storage when full.
template <class T> __forceinline void FxPushBackPointer(FxArray<T> &array, const T &value)
{
    if (array.count >= array.capacity)
    {
        FxArrayStorage<T> temp;
        unsigned length;
        if (array.capacity == 0)
            length = 1;
        else
            length = array.capacity * 2;
        temp.Initialize(length);
        while (temp.count < array.count)
            temp.AppendWord(array.data[temp.count]);
        temp.AppendWord(value);
        array.Swap(temp);
        temp.ReleaseStorage();
    }
    else
    {
        array.AppendWord(value);
    }
}

// The node-pointer array's growth members, one out-of-line copy each (0x00A10B20, 0x00A0E430).
template <> inline void FxArray<FxFaceGraphNode *>::Reserve(unsigned int length)
{
    ReserveWordArray(*this, length);
}

template <> inline void FxArray<FxFaceGraphNode *>::PushBack(FxFaceGraphNode *const &value)
{
    FxPushBackPointer(*this, value);
}

inline FxArrayStorage<FxString>::~FxArrayStorage()
{
    FxArray<FxString>::DestroyRange(data, data + count);
    ReleaseStorage();
}

class FxBone;
void ConstructAtFxBone(FxBone *);

} // namespace Face
} // namespace OC3Ent
