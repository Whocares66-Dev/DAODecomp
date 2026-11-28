#pragma once
#include <string.h>
#include "OC3Ent/Face/FxWString.h"

namespace OC3Ent
{
namespace Face
{
class FxArchive;
class FxString;
void *__cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void *, unsigned int);
void __cdecl FxFree(void *, int);
template <class T> __forceinline void FxSwap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}
template <class T> struct FxArrayBase
{
    T *data;
    unsigned int size;
    unsigned int length;
    enum CopyMode
    {
        copyInline
    };
    FxArrayBase(const FxArrayBase *source, CopyMode);
    FxArrayBase(const FxArrayBase &); // 0x00A08C90 for char
    FxArrayBase() : data(0), size(0), length(0)
    {
    }
    struct EmptyString
    {
    };
    __forceinline FxArrayBase(EmptyString) : data(0), size(0)
    {
        if (size)
            FxFree(data, size);
        length = 0;
    }
    __forceinline FxArrayBase(unsigned int n)
    {
        T *p;
        if (!n)
            p = 0;
        else
            p = static_cast<T *>(FxAlloc(n * sizeof(T)));
        data = p;
        size = n;
        length = 0;
    }
    __forceinline FxArrayBase(unsigned int n, bool terminated)
    {
        T *p;
        if (!n)
            p = 0;
        else
        {
            if (terminated)
                ++n;
            if (!n)
                p = 0;
            else
                p = static_cast<T *>(FxAlloc(n * sizeof(T)));
        }
        data = p;
        size = n;
        length = 0;
    }
    __forceinline ~FxArrayBase()
    {
        FxFree(data, size);
        data = 0;
        length = 0;
        size = 0;
    }
    __forceinline void Swap(FxArrayBase &other)
    {
        FxSwap(data, other.data);
        FxSwap(size, other.size);
        FxSwap(length, other.length);
    }

  private:
    friend class FxString;
    struct CopyContents
    {
    };
    __forceinline FxArrayBase(const FxArrayBase &, CopyContents);
};
template <> __forceinline FxArrayBase<char>::FxArrayBase(const FxArrayBase *sourceBuffer, CopyMode)
{
    const FxArrayBase &other = *sourceBuffer;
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
    char *buffer = !requested ? 0 : static_cast<char *>(FxAlloc(allocationSize));
    unsigned bufferSize = allocationSize;
    data = buffer;
    size = bufferSize;
    length = 0;
    unsigned elements = other.length;
    const char *source = other.data;
    memcpy(data, source, elements);
    length = other.length;
    if (length)
        data[length] = 0;
}

class FxString
{
  public:
    FxArrayBase<char> buf;
    __forceinline FxString() : buf(FxArrayBase<char>::EmptyString())
    {
    }
    __forceinline const char *c_str()
    {
        if (!buf.data)
        {
            char *buffer = static_cast<char *>(FxAlloc(16));
            char *oldBuffer = buf.data;
            buf.data = buffer;
            unsigned oldCapacity = buf.size;
            buf.size = 16;
            memset(&buf.length, 0, sizeof(buf.length));
            FxFree(oldBuffer, oldCapacity);
        }
        buf.data[buf.length] = 0;
        return buf.data;
    }
    __forceinline const char *GetData()
    {
        return c_str();
    }
    __declspec(noalias) FxArchive *FUN_00A08E60(FxArchive *); // 0x00A08E60
    explicit FxString(const FxArrayBase<char> &source);
    struct CopyBuffer
    {
    };
    __forceinline FxString(const FxString &source, CopyBuffer) : buf(source.buf)
    {
    }
    __forceinline FxString(const FxString *source, FxArrayBase<char>::CopyMode mode) : buf(&source->buf, mode)
    {
    }

    FxString *FUN_00A08CF0(const FxString &); // 0x00A08CF0
    FxString(unsigned int reserve);
#ifdef DAO_FX_STRING_LOCAL_COPY_CONSTRUCTOR
    __forceinline FxString(const FxString &other);
#else
    __forceinline FxString(const FxString &other) : buf(other.buf.length == 0 ? 0 : other.buf.length + 1)
    {
        buf.length = Copy(buf.data, other.buf.data, other.buf.length, other);
        if (buf.length)
            buf.data[buf.length] = 0;
    }
#endif
    static __forceinline unsigned Copy(char *dst, const char *src, unsigned n, const FxString &other)
    {
        memcpy(dst, src, n);
        return other.buf.length;
    }
    FxString(const char *__restrict str, unsigned int len);
    // Value returns and temporary layouts are proven by 0x0084D4F0.
    FxString Substring(unsigned int pos, unsigned int count);
    FxWString ToWide();
};
} // namespace Face
} // namespace OC3Ent
