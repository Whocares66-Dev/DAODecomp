#include <xmmintrin.h>
#include <intrin.h>

namespace Math {
union __declspec(align(16)) Vector4f {
    __m128 v;
    struct {
        float x, y, z, w;
    };
};
}

namespace GraphicsStructures {
class ClothWindChannel {
public:
    void Reset(float value);
    float target;
    float value;
    float lastStep;
    float lastDt;
};

class ClothWind {
public:
    Math::Vector4f direction;
    float channelResponse;
    float channelRateLimit;
    float strength;
    int pad1[(0x58 - 0x1c) / 4];
    float worldWindStrength;
    float worldWindTimer;
    float currentStrength;
    float gustStrength;
    float gustTimer;
    bool gusting;
    char pad2[0x70 - 0x6d];
    Math::Vector4f gustDirectionOffset;
    ClothWindChannel channels[4];
    void Reset();
};
}

void GraphicsStructures::ClothWindChannel::Reset(float value)
{
    this->value = value;
    this->target = value;
    this->lastStep = 0.0f;
    this->lastDt = 0.0f;
}
// FUNCTION: 0x005864E0
void GraphicsStructures::ClothWind::Reset()
{
    *(volatile bool*)&gusting = false;
    worldWindStrength = 0.0f;
    currentStrength = *(volatile float*)&strength;
    gustStrength = 0.0f;
    gustTimer = 0.0f;
    __declspec(align(16)) struct { float x, y, z, w; } tmp;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    gustDirectionOffset.v = *(__m128*)&tmp;
    *(volatile float*)&worldWindTimer = 0.0f;
    channels[0].Reset(*(volatile float*)&currentStrength);
    channels[1].Reset(direction.x);
    channels[2].Reset(direction.y);
    channels[3].Reset(direction.z);
}
