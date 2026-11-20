#include <math.h>

namespace Renderer {

class Camera {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94();
    virtual float GetFloat138();
};

class ShadowMaps {
public:
    class Partition {
    public:
        void BeginFrame(void* camera);

    private:
        char pad0[0xC0];
    public:
        float sliceStart;
        float sliceEnd;
    private:
        char pad1[0x6d0 - 0xC8];
    };

    static void __cdecl UpdateSplits(void* arg);

    static Camera* s_camera;
    static float* s_partitionDescriptions;
    static float s_farReachSquared;
    static float s_splitBlendReach;
    static float s_cameraNear;
    static float s_cameraFar;
    static Partition* s_partitions;
};

}

inline const float& Max(const float& a, const float& b) { return (a < b) ? b : a; }
inline float Min(float a, float b) { return (b < a) ? b : a; }
#define MAX(a,b) (((a) > (b)) ? (a) : (b))
#define MIN(a,b) (((a) < (b)) ? (a) : (b))

inline void ClampLo(float& v, const float& lo) { if (v <= lo) v = lo; }
inline void ClampHi(float& v, const float& hi) { if (hi <= v) v = hi; }

// FUNCTION: 0x00453740
void __cdecl Renderer::ShadowMaps::UpdateSplits(void* arg)
{
    float a = s_camera->GetFloat138();
    float n = s_partitionDescriptions[0], far = sqrtf(s_farReachSquared);
    if (a > 0.4f) {
        float d = (s_splitBlendReach - n) * a;
        n = n + d;
        far = far + d;
    }
    s_partitions->sliceStart = s_cameraNear;
    s_partitions->sliceEnd = n;
    s_partitions[1].sliceStart = n;
    s_partitions[1].sliceEnd = MIN(MAX(far, n), s_cameraFar);
    s_partitions->BeginFrame(arg);
    (s_partitions + 1)->BeginFrame(arg);
}
