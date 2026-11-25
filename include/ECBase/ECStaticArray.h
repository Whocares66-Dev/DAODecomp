#pragma once

namespace ECBase {
// The out-of-range default element of a FixedArray<T> as the exe names it: ECBase::ECStaticArray<T>::s_default
// (MeleeRing's places 0x00C35568 and corners; FixedArray<AttackRecord*> names its default 0x00C35340 after FixedArray).
// Owners read the array's data and count inline and fall back to this static.
template<class T> struct ECStaticArray { static T s_default; };
template<class T> T ECStaticArray<T>::s_default;
}
