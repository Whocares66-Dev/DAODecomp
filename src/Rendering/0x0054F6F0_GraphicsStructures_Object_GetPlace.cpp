namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() {}
    Vector4f(const Vector4f& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
}

namespace GraphicsStructures {
class Object {
public:
    Math::Vector4f GetPlace();
private:
    int pad0[0xfc / 4];
    Math::Vector4f place;
};
}

// FUNCTION: 0x0054F6F0
Math::Vector4f GraphicsStructures::Object::GetPlace()
{
    return place;
}
