#include <vector>

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int count);
};
}

// Pathfinding::Path constructs its ECDynArray<Vector3> of waypoints at +0x70.
// FUNCTION: 0x00A48030
template<>
ECBase::ECDynArray<Vector3>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count);
}

