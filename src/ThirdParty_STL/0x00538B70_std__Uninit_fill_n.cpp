#include <memory>
namespace Math {
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter();
    int unk04;
    struct Vec { float x,y,z; __forceinline Vec(const Vec& o):x(o.x),y(o.y),z(o.z) {} } a,b;
    int unk20, unk24, unk28, unk2C;
    float unk30;
    int unk34, unk38, unk3C;
};
}
// FUNCTION: 0x00538B70 std::_Uninit_fill_n<Math::CollisionOutputParameter*,unsigned int,Math::CollisionOutputParameter>
template void std::_Uninit_fill_n(Math::CollisionOutputParameter*, unsigned int, const Math::CollisionOutputParameter&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
