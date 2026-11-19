#include <math.h>

namespace Math {
class Vector4f {
public:
    float v[4];
};
}

class Vector3 {
public:
    float v[4];
    Vector3();
};

class CCAreaOfEffectObject {
public:
    char pad0[0x468];
    float radius;
    float width;
    float length;
    char pad1[0x483 - 0x474];
    unsigned char shape;
    char pad2[0x4c8 - 0x484];
    Math::Vector4f* corners;
    void SetShape(char shape, float a, float b);
};

// FUNCTION: 0x007E4920
void CCAreaOfEffectObject::SetShape(char shape, float a, float b)
{
    this->shape = (unsigned char)shape;
    switch ((unsigned char)shape) {
    case 'R':
        this->width = a;
        this->length = b;
        {
            float ha = a * 0.5f;
            float hb = b * 0.5f;
            this->radius = sqrtf((float)(ha * ha) + (float)(hb * hb));
        }
        this->corners = (Math::Vector4f*)new Vector3[4];
        break;
    case 'S':
        this->radius = a;
        return;
    }
}
