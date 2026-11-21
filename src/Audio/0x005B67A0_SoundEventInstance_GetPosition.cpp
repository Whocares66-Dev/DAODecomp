// Candidate for 0x005B67A0 SoundEventInstance::GetPosition.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};

namespace EclipsePrivate {

}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    Vector3 GetPosition();
};

// FUNCTION: 0x005B67A0
Vector3 SoundEventInstance::GetPosition()
{
    EclipsePrivate::CContent* c = content;
    if (c)
        return Vector3(c->position.x, c->position.y, c->position.z);
    return Vector3(0.0f, 0.0f, 0.0f);
}
