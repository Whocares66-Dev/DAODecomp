#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

struct __declspec(align(16)) Vec3A {
    float x, y, z;
    Vec3A() : x(0.0f), y(0.0f), z(0.0f) {}
};

namespace Renderer {

class ICameraInternal;
class ShadowMaps {
public:
    class Partition {
    public:
        void Invalidate();
    };

    static void SetCamera(ICameraInternal* camera);

    static void StopPartition();
    void RestoreTarget();

    static int s_flags;
    static int s_currentPartitionIndex;
    static int s_nearPartitionIndex;
    static int s_farPartitionIndex;
    static int s_partitions;
    static int s_shaderBuffer[0x24];

    static ICameraInternal* s_camera;
    static float s_cameraNear;
    static float s_cameraFar;
};

}

namespace Renderer {

class ICameraInternal {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void GetForward(Vec4* out);
    virtual void vf30();
    virtual void vf34();
    virtual void GetPosition(Vec4* out);
    virtual void vf3C();
    virtual float GetFar();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual float GetNear();
};

}

// FUNCTION: 0x00452960
void Renderer::ShadowMaps::SetCamera(ICameraInternal* camera)
{
    static float s_cameraMoveThresholdSq;
    static float s_cameraTurnThresholdCos;
    static Vec4 s_previousCameraPosition;
    static Vec4 s_previousCameraForward;
    Vec4 pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    s_camera = camera;
    s_camera->GetPosition(&pos);

    Vec4 fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;

    Vec4 delta;
    *(__m128*)&delta = _mm_sub_ps(*(__m128*)&pos, *(__m128*)&s_previousCameraPosition);

    s_camera->GetForward(&fwd);

    float dist = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
    float dot = (s_previousCameraForward.y * fwd.y + s_previousCameraForward.x * fwd.x)
        + s_previousCameraForward.z * fwd.z;
    if (dist > s_cameraMoveThresholdSq || dot < s_cameraTurnThresholdCos) {
        ((Partition*)s_partitions)->Invalidate();
        ((Partition*)(s_partitions + 0x6d0))->Invalidate();
    }

    *(__m128*)&s_previousCameraPosition = *(__m128*)&pos;
    *(__m128*)&s_previousCameraForward = *(__m128*)&fwd;

    s_cameraNear = s_camera->GetNear();
    s_cameraFar = s_camera->GetFar();
}
