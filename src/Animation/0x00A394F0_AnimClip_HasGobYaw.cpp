#include <math.h>

struct Quaternion {
    float x, y, z, w;
    static float __cdecl Yaw(Quaternion* q);
};

class AnimClip {
public:
    int GetLengthMs();
    bool GetGobRotation(int timeMs, Quaternion* out);
    bool HasGobYaw();
};

// FUNCTION: 0x00A394F0
bool AnimClip::HasGobYaw()
{
    bool result = false;
    int len = GetLengthMs();
    Quaternion q;
    q.x = 0.0f;
    q.y = 0.0f;
    q.z = 0.0f;
    q.w = 1.0f;
    if (GetGobRotation(len, &q)) {
        float y = (float)fabs(Quaternion::Yaw(&q));
        result = y > 9.999999974752427e-07f;
    }
    return result;
}
