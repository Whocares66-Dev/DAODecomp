// Candidate for 0x0076EC30 CameraControllerExplore::GetFocus. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Vector3f {
    float x;
    float y;
    float z;
    Vector3f& operator=(const Vector3f& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class CameraControllerExplore {
public:
    Vector3f GetFocus() const;
    int pad0[0x70 / 4];
    Math::Vector4f focus;
};

// FUNCTION: 0x0076EC30
Vector3f CameraControllerExplore::GetFocus() const
{
    Vector3f r;
    r.x = focus.x;
    r.y = focus.y;
    r.z = focus.z;
    return r;
}
