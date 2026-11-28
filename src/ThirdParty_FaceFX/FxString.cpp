#include <new>
#include "OC3Ent/Face/FxString.h"

// From src/ThirdParty_FaceFX/0x0084C8D0_OC3Ent_Face_FxString_FxString.cpp

// FUNCTION: 0x0084C8D0
OC3Ent::Face::FxString::FxString(unsigned reserve) : buf(reserve == 0 ? 0 : reserve + 1)
{
}

// FUNCTION: 0x0084C930
OC3Ent::Face::FxString::FxString(const char *__restrict str, unsigned int len)
{
    if (str)
    {
        if (len == 0xFFFFFFFF)
        {
            len = strlen(str);
        }
        if (len)
        {
            FxArrayBase<char> temp(len + 1);
            memcpy(temp.data, str, len);
            temp.length = len;
            buf.Swap(temp);
            buf.data[buf.length] = 0;
        }
    }
}

// FUNCTION: 0x0084CA40
OC3Ent::Face::FxString OC3Ent::Face::FxString::Substring(unsigned int pos, unsigned int count)
{
    if (pos < buf.length)
    {
        if (count == 0xFFFFFFFF)
            count = buf.length - pos;
        return FxString(buf.data + pos, count);
    }
    else
    {
        return FxString(0);
    }
}

// FUNCTION: 0x0084CA90
OC3Ent::Face::FxWString OC3Ent::Face::FxString::ToWide()
{
    if (buf.data == 0)
    {
        void *p = OC3Ent::Face::FxAlloc(0x10);
        void *old = buf.data;
        buf.data = (char *)p;
        int oldSize = buf.size;
        buf.size = 0x10;
        *(volatile int *)&buf.length = 0;
        OC3Ent::Face::FxFree(old, oldSize);
    }
    ((char *)buf.data)[buf.length] = 0;
    return FxWString((const char *)buf.data);
}

template <class T>
static __forceinline void CopyFxStringBuffer(OC3Ent::Face::FxArrayBase<T> &destination,
                                             const OC3Ent::Face::FxArrayBase<T> &src)
{
    unsigned int n = src.length;
    T *p;
    if (n == 0)
        p = 0;
    else
    {
        ++n;
        if (n == 0)
            p = 0;
        else
            p = static_cast<T *>(OC3Ent::Face::FxAlloc(n * sizeof(T)));
    }
    destination.data = p;
    destination.size = n;
    destination.length = 0;
    memcpy(destination.data, src.data, src.length * sizeof(T));
    destination.length = src.length;
    if (destination.length)
        destination.data[destination.length] = 0;
}

template <class T> __forceinline OC3Ent::Face::FxArrayBase<T>::FxArrayBase(const FxArrayBase &src, CopyContents)
{
    CopyFxStringBuffer(*this, src);
}

// FUNCTION: 0x00A08C90
template <class T> OC3Ent::Face::FxArrayBase<T>::FxArrayBase(const FxArrayBase &src)
{
    CopyFxStringBuffer(*this, src);
}

template OC3Ent::Face::FxArrayBase<char>::FxArrayBase(const FxArrayBase &);

// The string contains only its buffer, so this copy constructor folds with the buffer copy.
OC3Ent::Face::FxString::FxString(const FxArrayBase<char> &source) : buf(source, FxArrayBase<char>::CopyContents())
{
}

// FUNCTION: 0x00A08CF0
OC3Ent::Face::FxString *OC3Ent::Face::FxString::FUN_00A08CF0(const FxString &source)
{
    FxArrayBase<char> pending(source.buf);
    char *oldData = static_cast<char *volatile &>(buf.data);
    buf.data = pending.data;
    unsigned oldSize = buf.size;
    buf.size = pending.size;
    buf.length = pending.length;
    pending.data = oldData;
    pending.size = oldSize;
    return this;
}

// Keep comparisons out of line as in the FaceFX library.
#pragma function(memcmp)

// FUNCTION: 0x00A08D30
bool FUN_00A08D30(OC3Ent::Face::FxString &a, OC3Ent::Face::FxString &b)
{
    unsigned int count = a.buf.length;
    if (count == b.buf.length)
    {
        if (!b.buf.data)
        {
            char *p = (char *)OC3Ent::Face::FxAlloc(16);
            char *old = b.buf.data;
            b.buf.data = p;
            unsigned int capacity = b.buf.size;
            b.buf.size = 16;
            (volatile unsigned &)b.buf.length = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        b.buf.data[b.buf.length] = 0;
        char *data = b.buf.data;
        if (!a.buf.data)
        {
            char *p = (char *)OC3Ent::Face::FxAlloc(16);
            char *old = a.buf.data;
            a.buf.data = p;
            unsigned int capacity = a.buf.size;
            a.buf.size = 16;
            (volatile unsigned &)a.buf.length = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        a.buf.data[a.buf.length] = 0;
        return !memcmp(a.buf.data, data, (volatile unsigned &)count);
    }
    return false;
}

// FUNCTION: 0x00A08DE0
bool FUN_00A08DE0(OC3Ent::Face::FxString &value, const char *text)
{
    if (text && value.buf.length == strlen(text))
    {
        unsigned int count = value.buf.length;
        if (!value.buf.data)
        {
            void *p = OC3Ent::Face::FxAlloc(16);
            void *old = value.buf.data;
            value.buf.data = static_cast<char *>(p);
            unsigned int size = value.buf.size;
            (volatile unsigned &)value.buf.size = 16;
            (volatile unsigned &)value.buf.length = 0;
            OC3Ent::Face::FxFree(old, size);
        }
        value.buf.data[value.buf.length] = 0;
        return memcmp(value.buf.data, text, count) == 0;
    }
    return false;
}

// FUNCTION: 0x00A13300
void ConstructAtFxString(OC3Ent::Face::FxString *storage, const OC3Ent::Face::FxString &source)
{
    using OC3Ent::Face::FxString;
    new (storage) FxString(source, FxString::CopyBuffer());
}
