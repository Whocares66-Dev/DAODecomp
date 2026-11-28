#include <new>
#include <string.h>

namespace OC3Ent
{
namespace Face
{
void *FxAlloc(unsigned size);
void FxFree(void *p, unsigned size);
} // namespace Face
} // namespace OC3Ent

template <class T> __forceinline T *Allocate(const unsigned &count)
{
    return !count ? 0 : static_cast<T *>(OC3Ent::Face::FxAlloc(count * sizeof(T)));
}

template <class T> __forceinline void Swap(T &a, T &b)
{
    T old = a;
    a = b;
    b = old;
}

struct Entry
{
    char *data;
    unsigned capacity;
    unsigned length;
    unsigned short unk0C;

    __forceinline Entry(const Entry &other)
    {
        unsigned allocationSize;
        unsigned requested;
        if (other.length == 0)
        {
            requested = 0;
            static_cast<volatile unsigned &>(allocationSize) = requested;
        }
        else
        {
            requested = other.length + 1;
            static_cast<volatile unsigned &>(allocationSize) = requested;
        }
        char *buffer = !requested ? 0 : static_cast<char *>(OC3Ent::Face::FxAlloc(allocationSize));
        unsigned bufferSize = allocationSize;
        data = buffer;
        capacity = bufferSize;
        length = 0;
        unsigned bytes = other.length;
        const char *source = other.data;
        memcpy(data, source, bytes);
        length = other.length;
        if (length)
            data[length] = 0;
        unk0C = other.unk0C;
    }

    ~Entry()
    {
        OC3Ent::Face::FxFree(data, capacity);
    }
};

void FxFace_CopyConstructAt(void *, const Entry *);
void FUN_00A1AB10(Entry *first, Entry *end);

struct Buffer
{
    Entry *data;
    unsigned capacity;
    unsigned length;

    __forceinline Buffer(const unsigned &count)
    {
        data = Allocate<Entry>(count);
        capacity = count;
        length = 0;
    }

    ~Buffer()
    {
        FUN_00A1AB10(data, data + length);
        OC3Ent::Face::FxFree(data, capacity * sizeof(Entry));
    }
};

struct Bucket
{
    Entry *data;
    unsigned capacity, length;
    void FUN_00A0EE60(Entry *);
};

template <class T> __forceinline void Construct(T *destination, const T &source)
{
    new (destination) T(source);
}

// Appends a string and its associated 16-bit value, growing the bucket when
// full.
// FUNCTION: 0x00A0EE60
void Bucket::FUN_00A0EE60(Entry *entry)
{
    if (length >= capacity)
    {
        unsigned count;
        if (capacity == 0)
            count = 1;
        else
            count = capacity * 2;
        Buffer replacement(count);
        for (; replacement.length < length; ++replacement.length)
            Construct(replacement.data + replacement.length, data[replacement.length]);
        FxFace_CopyConstructAt(replacement.data + replacement.length, entry);
        Swap(data, replacement.data);
        Swap(capacity, replacement.capacity);
        ++replacement.length;
        Swap(length, replacement.length);
    }
    else
    {
        FxFace_CopyConstructAt(data + length, entry);
        ++length;
    }
}
