__forceinline float Dot(const float* a,const float* b) { return a[1]*b[1]+a[0]*b[0]+a[2]*b[2]; }
namespace Renderer {

class CShadowCasterCuller {
public:
    bool SweepSphereAgainstPlane(float* outLo, float* outHi, int plane, float* point, float radius);
    char pad0[0x170];
    float planeData[32];
    char pad1[0xa0];
    float sunDirection[3];
};

}

// FUNCTION: 0x00A247F0
bool Renderer::CShadowCasterCuller::SweepSphereAgainstPlane(float* outLo, float* outHi, int plane, float* point, float radius)
{
    static float s_infiniteTime = 1e32f;
    float dot = Dot(&planeData[plane * 8], sunDirection);
    float d0 = Dot(&planeData[plane * 8], point);
    float dist = d0 + planeData[plane * 8 + 3];
    if (dot == 0.0f) {
        if (dist >= -radius) {
            *outLo = 0.0f;
            *outHi = s_infiniteTime;
            return true;
        }
        return false;
    }
    float t1 = (radius - dist) / dot;
    float t2 = (-radius - dist) / dot;
    if (t1 < t2) {
        radius = t1;
    } else {
        radius = t2;
    }
    *outLo = radius;
    if (t1 > t2) {
        radius = t1;
    } else {
        radius = t2;
    }
    *outHi = radius;
    return true;
}
