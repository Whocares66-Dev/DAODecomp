// Candidate for 0x005D1D40 std::vector<Math::CollisionOutputParameter>::resize. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.
#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>

namespace Math {
struct Vector3 {
    float x, y, z;
    Vector3() {}
    void Set(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }
};

class CollisionOutputParameter {
public:
    int unk4;
    Vector3 unk8;
    Vector3 unk14;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    float unk30;
    int unk34;
    int unk38;
    int unk3C;
    CollisionOutputParameter()
    {
        unk3C = 0;
        unk8.Set(0.0f, 0.0f, 0.0f);
        unk14.Set(0.0f, 0.0f, 1.0f);
        unk20 = 0;
        unk24 = 0;
        unk28 = -1;
        unk2C = 0;
        unk30 = 0.0f;
        unk4 = 0;
        unk34 = -1;
        unk38 = -1;
    }
    virtual ~CollisionOutputParameter() {}
    virtual void Reset();
};
}

// FUNCTION: 0x005D1D40 std::vector<Math::CollisionOutputParameter>::resize
template class std::vector<Math::CollisionOutputParameter>;
