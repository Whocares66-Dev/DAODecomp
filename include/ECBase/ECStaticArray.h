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

// The byte instance: Core::PointerArray's {data, count} with the out-of-range
// byte 0x00C32058 (read by ObjectNodeMeshBlueprint::ApplyMorph 0x0057D940 and
// ScriptCommand::GETCLUSTERCENTER 0x00671980). Its constructor 0x0057CBE0 and
// Resize 0x00666E70 are the byte instances of the {data, count} template's
// 0x00455B30 and 0x007CB2F0; ByteArray and GraphicsStructures::ByteBuffer
// carry them under their library names.
template <> struct ECStaticArray<unsigned char> : public Core::PointerArray
{
    static unsigned char s_default;
    __forceinline unsigned char &At(unsigned int i)
    {
        return i >= count ? s_default : static_cast<unsigned char *>(data)[i];
    }
};
} // namespace ECBase
