// Candidate for 0x004D4250 Math::Plane::Plane.

namespace Math {
struct N3 {
    float v[3];
    N3() { v[0] = 0; v[1] = 0; v[2] = 1; }
};
class Plane {
public:
    virtual ~Plane() {}
    int pad0[3];
    N3 n;
    float distance;
    Plane();
};
}

// FUNCTION: 0x004D4250
Math::Plane::Plane()
{
    distance = 0;
}
