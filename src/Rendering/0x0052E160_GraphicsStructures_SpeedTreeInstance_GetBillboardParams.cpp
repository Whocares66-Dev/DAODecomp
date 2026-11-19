#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[8];
    Math::Vector4f position;
    Math::Vector4f tint;
    int pad1[8];
    float yaw;
    float scale;
    int pad2[0x2A];
    short pad3[3];
    unsigned char drawDistanceStep;
    void GetBillboardParams(float* outPosition, float* outYaw, float* outScale, float* outTint, int* drawDistance);
};
}

// FUNCTION: 0x0052E160
void GraphicsStructures::SpeedTreeInstance::GetBillboardParams(float* outPosition, float* outYaw, float* outScale, float* outTint, int* drawDistance)
{
    *(__m128*)outPosition = *(__m128*)&position;
    *outYaw = yaw;
    *outScale = scale;
    float fVar1 = tint.y;
    float fVar2 = tint.z;
    float fVar3 = tint.w;
    *outTint = tint.x;
    outTint[1] = fVar1;
    outTint[2] = fVar2;
    outTint[3] = fVar3;
    *drawDistance = (int)(char)drawDistanceStep;
}
