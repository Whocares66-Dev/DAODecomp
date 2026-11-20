#include <vector>
struct NxVec3 {
    float x, y, z;
    ~NxVec3();
    bool operator==(const NxVec3& other) const { return x == other.x; }
    bool operator<(const NxVec3& other) const { return x < other.x; }
};
// FUNCTION: 0x00823B60 std::vector<NxVec3>::_Destroy
template class std::vector<NxVec3>;
