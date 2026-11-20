#include <string.h>
namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    Vector4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    ~Vector4f() {}
    Vector4f& operator=(const Vector4f& o) { memcpy(this, &o, sizeof(Vector4f)); return *this; }
    static const Vector4f& GetOrigin() {
        static Vector4f s_vector(0.0f, 0.0f, 0.0f, 1.0f);
        return s_vector;
    }
};
}

namespace GraphicsStructures {
class AgeMapKey {
public:
    float percentLifeElapsed;
    float inverseGapFromPrevious;
    Math::Vector4f color;
    float scaleX;
    float scaleY;
    AgeMapKey();
};
}

// FUNCTION: 0x0053FF80
GraphicsStructures::AgeMapKey::AgeMapKey() : color()
{
    percentLifeElapsed = 0.0f;
    inverseGapFromPrevious = 0.0f;
    color = Math::Vector4f::GetOrigin();
    scaleX = 1.0f;
    scaleY = 1.0f;
}
