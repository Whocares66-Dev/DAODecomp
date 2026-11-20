#include <algorithm>
namespace Math {
struct CollisionOutputParameter {
    int unk00; int unk04; float unk08, unk0C, unk10, unk14, unk18, unk1C;
    int unk20, unk24, unk28, unk2C; float unk30; int unk34, unk38, unk3C;
    __forceinline CollisionOutputParameter& operator=(const CollisionOutputParameter& o) {
        char* d = (char*)this + 4;
        const char* s = (const char*)&o + 4;
        unk04 = o.unk04;
        unk08 = o.unk08;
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
        return *this;
    }
};
}
// FUNCTION: 0x005CF9B0 std::_Copy_opt<Math::CollisionOutputParameter*,Math::CollisionOutputParameter*>
template Math::CollisionOutputParameter* std::_Copy_opt(Math::CollisionOutputParameter*, Math::CollisionOutputParameter*, Math::CollisionOutputParameter*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
