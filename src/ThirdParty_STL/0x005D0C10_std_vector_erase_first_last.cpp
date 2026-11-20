#include <vector>
namespace Math {
struct CollisionOutputParameter {
    virtual ~CollisionOutputParameter();
    int unk4[15];
    CollisionOutputParameter& operator=(const CollisionOutputParameter&);
};
}
// FUNCTION: 0x005D0C10 std::vector<Math::CollisionOutputParameter>::erase
template class std::vector<Math::CollisionOutputParameter>;
