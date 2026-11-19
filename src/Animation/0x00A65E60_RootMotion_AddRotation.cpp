// Candidate for 0x00A65E60 RootMotion::AddRotation.

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class Quaternion {
public:
    static Math::Vector4f* Multiply(Math::Vector4f* out, const Math::Vector4f* a, const Math::Vector4f* b);
};

class RootMotion {
public:
    void AddRotation(const Math::Vector4f* rot);
private:
    char pad0[0x10];
    Math::Vector4f baseOrientation;
    Math::Vector4f currentOrientation;
};

// FUNCTION: 0x00A65E60
void RootMotion::AddRotation(const Math::Vector4f* rot)
{
    Math::Vector4f tmp;
    Math::Vector4f* dst = &baseOrientation;
    Math::Vector4f* p = Quaternion::Multiply(&tmp, rot, dst);
    dst->x = p->x;
    dst->y = p->y;
    dst->z = p->z;
    dst->w = p->w;
    dst = &currentOrientation;
    p = Quaternion::Multiply(&tmp, rot, dst);
    dst->x = p->x;
    dst->y = p->y;
    dst->z = p->z;
    dst->w = p->w;
}
