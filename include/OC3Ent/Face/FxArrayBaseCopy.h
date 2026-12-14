#pragma once

#include "OC3Ent/Face/FxString.h"

namespace OC3Ent
{
namespace Face
{
// Shared by FxString and FxArchive so VC8 can analyze the out-of-line copy
// when compiling both string operations and class-version insertion.
template <class T> __forceinline void CopyFxStringBuffer(FxArrayBase<T> &destination, const FxArrayBase<T> &src)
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
            p = static_cast<T *>(FxAlloc(n * sizeof(T)));
    }
    destination.data = p;
    destination.size = n;
    destination.length = 0;
    memcpy(destination.data, src.data, src.length * sizeof(T));
    destination.length = src.length;
    if (destination.length)
        destination.data[destination.length] = 0;
}

template <class T> __forceinline FxArrayBase<T>::FxArrayBase(const FxArrayBase &src, CopyContents)
{
    CopyFxStringBuffer(*this, src);
}

template <class T> inline __declspec(noinline) FxArrayBase<T>::FxArrayBase(const FxArrayBase &src)
{
    CopyFxStringBuffer(*this, src);
}
} // namespace Face
} // namespace OC3Ent
