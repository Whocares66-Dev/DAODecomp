#include <vector>
namespace Math {
struct CollisionOutputParameter {
    virtual ~CollisionOutputParameter();
    int unk4[15];
    bool operator==(const CollisionOutputParameter& other) const { return this == &other; }
    bool operator<(const CollisionOutputParameter& other) const { return this < &other; }
};
}
// FUNCTION: 0x00538C60 std::vector<Math::CollisionOutputParameter>::_Destroy
template class std::vector<Math::CollisionOutputParameter>;
