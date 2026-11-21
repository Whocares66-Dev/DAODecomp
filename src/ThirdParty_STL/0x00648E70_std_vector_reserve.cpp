#include <vector>
namespace Math {
struct Vec3 { float x, y, z; Vec3() {} Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {} };
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter();
    int unk04;
    Vec3 unk08, unk14;
    int unk20, unk24, unk28, unk2C;
    float unk30;
    int unk34, unk38, unk3C;
    bool operator==(const CollisionOutputParameter& o) const { return this == &o; }
    bool operator<(const CollisionOutputParameter& o) const { return this < &o; }
};
}
// FUNCTION: 0x00648E70 std::vector<Math::CollisionOutputParameter>::reserve
template class std::vector<Math::CollisionOutputParameter>;

