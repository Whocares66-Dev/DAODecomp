#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

__declspec(align(16)) struct Quat4 {
    float x, y, z, w;
};

class CameraRig {
public:
    char pad0[0x70];
    Vec4 finalPosition;
    Vec4 rawPosition;
    Quat4 orientation;
    float fieldOfViewDegrees;
    bool GetCutsceneCameraView(void* outPosition, void* outOrientation, float* outFov);
    bool UpdateCutsceneCamera(float dt, void* record);
};

// FUNCTION: 0x006C27B0
bool CameraRig::UpdateCutsceneCamera(float dt, void* record)
{
    float fov;
    Quat4 orient;
    Vec4 position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orient.x = 0.0f;
    orient.y = 0.0f;
    orient.z = 0.0f;
    orient.w = 1.0f;
    if (GetCutsceneCameraView(&position, &orient, &fov)) {
        __m128& p = *(__m128*)&position;
        _mm_store_ps((float*)&rawPosition, p);
        _mm_store_ps((float*)&finalPosition, p);
        orientation.x = orient.x;
        orientation.y = orient.y;
orientation.z = orient.z;
        orientation.w = orient.w;
        fieldOfViewDegrees = fov;
    }
    return false;
}



