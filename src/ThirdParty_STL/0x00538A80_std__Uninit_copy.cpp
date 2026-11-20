#include <memory>
namespace Math {
struct Vec3 { float x, y, z; Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {} };
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter();
    int unk04;
    Vec3 unk08, unk14;
    int unk20, unk24, unk28, unk2C;
    float unk30;
    int unk34, unk38, unk3C;
};
}
// FUNCTION: 0x00538A80 std::_Uninit_copy<Math::CollisionOutputParameter*,Math::CollisionOutputParameter*>
template Math::CollisionOutputParameter* std::_Uninit_copy(Math::CollisionOutputParameter*, Math::CollisionOutputParameter*, Math::CollisionOutputParameter*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

