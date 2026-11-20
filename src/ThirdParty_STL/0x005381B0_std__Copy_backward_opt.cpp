#include <algorithm>

namespace Math {
struct Vector3 {
    float x, y, z;

    __forceinline Vector3& operator=(const Vector3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct CollisionOutputParameter {
    virtual ~CollisionOutputParameter();
    virtual void Reset();

    int unk04;
    Vector3 unk08;
    Vector3 unk14;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    float unk30;
    int unk34;
    int unk38;
    int unk3C;
};
}

// FUNCTION: 0x005381B0 std::_Copy_backward_opt
template Math::CollisionOutputParameter* std::_Copy_backward_opt(
    Math::CollisionOutputParameter*, Math::CollisionOutputParameter*,
    Math::CollisionOutputParameter*, std::forward_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
