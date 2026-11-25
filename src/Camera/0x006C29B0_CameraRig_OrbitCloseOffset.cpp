#include "CameraRig.h"
struct Vec3 {
    float x;
    float y;
    float z;
};

struct OrbitSource {
    char pad0[0x40];
    float blend;
    char pad1[4];
    float pitchRate;
};


// FUNCTION: 0x006C29B0
Vec3 CameraRig::OrbitCloseOffset(const OrbitSource* src)
{
    Vec3 r;
    r.x = src->blend;
    r.y = measuredYaw;
    r.z = src->pitchRate;
    return r;
}
