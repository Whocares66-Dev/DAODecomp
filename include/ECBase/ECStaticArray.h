#pragma once

namespace ECBase {
// Fixed-size array {data +0, count +4} with a per-type out-of-range fallback static s_default
// (e.g. MeleeRing's places 0x00C35568, CSpeedTreeWind::WindInstance::Oscillation::values).
template<class T> struct ECStaticArray {
    T* data;
    unsigned int count;
    static T s_default;
    __forceinline T& At(unsigned int i) { return i >= count ? s_default : data[i]; }
};
template<class T> T ECStaticArray<T>::s_default;
}
