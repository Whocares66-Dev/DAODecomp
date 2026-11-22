#include <algorithm>
#include "Math/CollisionOutputParameter.h"

__forceinline void CopyCollisionOutput(Math::CollisionOutputParameter& dest, const Math::CollisionOutputParameter& src) {
        char* d = (char*)&dest + 4;
        const char* s = (const char*)&src + 4;
        *(int*)&dest.unk4 = *(const int*)&src.unk4;
        dest.f8 = src.f8;
        *(float*)(d +8) = *(const float*)(s +8);
        *(float*)(d +12) = *(const float*)(s +12);
        *(float*)(d +16) = *(const float*)(s +16);
        *(float*)(d +20) = *(const float*)(s +20);
        *(float*)(d +24) = *(const float*)(s +24);
        *(int*)(d +28) = *(const int*)(s +28);
        *(int*)(d +32) = *(const int*)(s +32);
        *(int*)(d +36) = *(const int*)(s +36);
        *(int*)(d +40) = *(const int*)(s +40);
        *(float*)(d +44) = *(const float*)(s +44);
        *(int*)(d +48) = *(const int*)(s +48);
        *(int*)(d +52) = *(const int*)(s +52);
        *(int*)(d +56) = *(const int*)(s +56);
}

namespace std {
// FUNCTION: 0x005CF9B0 std::_Copy_opt<Math::CollisionOutputParameter*,Math::CollisionOutputParameter*>
template<> Math::CollisionOutputParameter* _Copy_opt(
    Math::CollisionOutputParameter* first, Math::CollisionOutputParameter* last,
    Math::CollisionOutputParameter* dest, forward_iterator_tag,
    _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag) {
    for (; first != last; ++dest, ++first) {
        CopyCollisionOutput(*dest, *first);
    }
    return dest;
}
}
