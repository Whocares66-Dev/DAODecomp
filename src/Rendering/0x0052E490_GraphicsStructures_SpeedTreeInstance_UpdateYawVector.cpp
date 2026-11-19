#include <dao_x87.h>
#include <math.h>

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    char pad0[0x60];
    float yaw;
    char pad1[0xD0 - 0x64];
    float yawVector[4];
    void UpdateYawVector();
};
}

// FUNCTION: 0x0052E490
void GraphicsStructures::SpeedTreeInstance::UpdateYawVector()
{
    float angle = yaw;
    float zero = 0.0f;
    if (angle < zero) {
        angle = (float)fmod((double)angle, 6.2831854820251465) + 6.2831854820251465;
    }
    float s;
    float c;
    DAO_SinCos(angle, &s, &c);
    yawVector[0] = s;
    yawVector[1] = c;
    yawVector[2] = -s;
    yawVector[3] = 0.0f;
}
