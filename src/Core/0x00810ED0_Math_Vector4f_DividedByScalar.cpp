// Candidate for 0x00810ED0 Math::Vector4f::DividedByScalar. Check: python tools/daocheck.py <this file>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void* DividedByScalar(void* out, float divisor);
};
}

// FUNCTION: 0x00810ED0
void* Math::Vector4f::DividedByScalar(void* out, float divisor) {
    float inv = 1.0f / divisor;
    float* o = (float*)out;
    o[0] = x * inv;
    o[1] = y * inv;
    o[2] = z * inv;
    o[3] = w * inv;
    return out;
}
