// Candidate for 0x00A48380 Pathfinding::Path::AddWaypoint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template <class T>
struct vector {
    void push_back(const T& value);
};
}

namespace Pathfinding {

struct Vector3 {
    float x;
    float y;
    float z;
};

class Path {
public:
    int pad0[0x70 / 4];
    std::vector<Vector3> waypoints;

    void AddWaypoint(const Vector3& point);
};

}

// FUNCTION: 0x00A48380
void Pathfinding::Path::AddWaypoint(const Vector3& point)
{
    waypoints.push_back(point);
}
