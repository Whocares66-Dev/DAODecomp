#pragma once
#include "Core/PointerArray.h"

namespace Math
{
class Vector4f;
}

namespace ECBase
{
// Fixed-size array {data +0, count +4} with a per-type out-of-range fallback
// static s_default (e.g. MeleeRing's places 0x00C35568,
// CSpeedTreeWind::WindInstance::Oscillation::values).
template <class T> struct ECStaticArray
{
    T *data;
    unsigned int count;
    static T s_default;
    __forceinline T &At(unsigned int i)
    {
        return i >= count ? s_default : data[i];
    }
    void DeleteElements();
};
template <class T> T ECStaticArray<T>::s_default;

template <> struct ECStaticArray<Math::Vector4f> : public Core::PointerArray
{
    static Math::Vector4f s_default;
    ECStaticArray(unsigned int count);
    ~ECStaticArray() throw()
    {
        Free();
    }
    Math::Vector4f *At(unsigned int index);
};
} // namespace ECBase
