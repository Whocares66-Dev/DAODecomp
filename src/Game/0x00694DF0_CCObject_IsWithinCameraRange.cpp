// Candidate for 0x00694DF0 CCObject::IsWithinCameraRange. Check: python tools/daocheck.py <this file>

class CCObject;

namespace World {
float __cdecl DistanceToCamera(void* object);
}

class CCObject {
public:
    bool IsWithinCameraRange();
};

// FUNCTION: 0x00694DF0
bool CCObject::IsWithinCameraRange()
{
    float d = World::DistanceToCamera(this);
    if (60.0 < d) {
        return false;
    }
    return true;
}
