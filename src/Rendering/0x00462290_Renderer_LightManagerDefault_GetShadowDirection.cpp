namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace Renderer {
class LightManagerDefault {
public:
    int pad0[0x30];
    Math::Vector4f shadowDirection;
    bool GetShadowDirection(float* out);
};
}

// FUNCTION: 0x00462290
bool Renderer::LightManagerDefault::GetShadowDirection(float* out)
{
    unsigned* o = (unsigned*)out;
    unsigned ax = *(unsigned*)&shadowDirection.x;
    o[0] = ax;
    unsigned ay = *(unsigned*)&shadowDirection.y;
    o[1] = ay;
    unsigned az = *(unsigned*)&shadowDirection.z;
    out[3] = 1.0f;
    o[2] = az;
    return true;
}
