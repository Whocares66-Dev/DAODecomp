#define DAO_FX_STRING_LOCAL_COPY_CONSTRUCTOR
#include "OC3Ent/Face/FxString.h"
#include <new>
#include <string.h>

namespace OC3Ent
{
namespace Face
{
// Preserve the copy-inlining shape used by the bucket append routine.
__forceinline FxString::FxString(const FxString &other) : buf(other.buf.length == 0 ? 0 : other.buf.length + 1)
{
    unsigned length = other.buf.length;
    const char *source = other.buf.data;
    memcpy(buf.data, source, length);
    buf.length = other.buf.length;
    if (buf.length)
        buf.data[buf.length] = 0;
}

void *FxAlloc(unsigned);
void FxFree(void *, unsigned);

struct Entry
{
    FxString key;
    unsigned value;
    __forceinline Entry(const Entry &e) : key(e.key), value(e.value)
    {
    }
};

void FUN_00A09100(void *, const Entry *);
void FUN_00A1AB10(Entry *, Entry *);

template <class T> struct FxArray
{
    T *data;
    unsigned capacity;
    unsigned size;
    __forceinline FxArray(unsigned n)
    {
        if (n == 0)
            data = 0;
        else
            data = static_cast<T *>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }
    ~FxArray()
    {
        FUN_00A1AB10(data, data + size);
        FxFree(data, capacity * sizeof(T));
    }
    void FUN_00A15D40(const T &);
};

template <class T> __forceinline void Copy(void *dst, const T &src)
{
    new (dst) T(src);
}

// Appends a string and its value to a hash bucket, growing the bucket when
// full.
// FUNCTION: 0x00A15D40
template <> void FxArray<Entry>::FUN_00A15D40(const Entry &entry)
{
    if (size >= capacity)
    {
        unsigned cap = capacity == 0 ? 1 : capacity * 2;
        FxArray tmp(cap);
        while (tmp.size < size)
        {
            Copy(tmp.data + tmp.size, data[tmp.size]);
            ++tmp.size;
        }
        FUN_00A09100(tmp.data + tmp.size, &entry);
        ++tmp.size;
        Entry *oldData = data;
        data = tmp.data;
        tmp.data = oldData;
        unsigned oldCapacity = capacity;
        capacity = tmp.capacity;
        tmp.capacity = oldCapacity;
        unsigned oldSize = size;
        size = tmp.size;
        tmp.size = oldSize;
    }
    else
    {
        FUN_00A09100(data + size, &entry);
        ++size;
    }
}
} // namespace Face
} // namespace OC3Ent
