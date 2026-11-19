namespace Math {
struct Quaternion {
    float x;
    float y;
    float z;
    float w;
    Quaternion() {}
    Quaternion(const Quaternion& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
}

namespace GraphicsStructures {
class Object {
public:
    Math::Quaternion GetOrientation();
private:
    int pad0[0x11c / 4];
    Math::Quaternion orientation;
};
}

// FUNCTION: 0x0054F720
Math::Quaternion GraphicsStructures::Object::GetOrientation()
{
    return orientation;
}
