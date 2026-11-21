#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class Quaternion {
public:
    Vec4* GetXAxis(Vec4* out) const;
};

class CameraRig {
public:
    int pad0[0x70 / 4];
    __m128 unk70;
    int pad1[0x10 / 4];
    Quaternion quat;
    void SetPosition(Vec4* pos, float w, int mode);
};

class GameModePartyPicker {
public:
    int pad0[0x58 / 4];
    CameraRig* rig;
    bool HandleMessage_PanCameraRightMessage(void* msg);
};

// FUNCTION: 0x007659E0
bool GameModePartyPicker::HandleMessage_PanCameraRightMessage(void* msg)
{
    Vec4 axis;
    Vec4 pos;
    Vec4* out = &axis;
    CameraRig* r = rig;
    Quaternion* __restrict q = &r->quat;
    Vec4* ax = q->GetXAxis(out);
    *(__m128*)&pos = _mm_add_ps(r->unk70, *(__m128*)ax);
    rig->SetPosition(&pos, 1.0f, 3);
    return true;
}
