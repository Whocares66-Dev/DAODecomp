#include <xmmintrin.h>
#include "Renderer/ICameraInternal.h"  // verified class header (tools/adopt.py)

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
    s_camera->GetPosition(&pos.x);

    Vec4 fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;

    Vec4 delta;
    *(__m128*)&delta = _mm_sub_ps(*(__m128*)&pos, *(__m128*)&s_previousCameraPosition);

    s_camera->GetForward(&fwd.x);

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
