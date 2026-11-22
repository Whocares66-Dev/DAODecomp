#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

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
    __declspec(align(16)) Vec4 axis;
    __declspec(align(16)) Vec4 pos;
    Vec4* out = &axis;
    CameraRig* r = rig;
    Quaternion* __restrict q = &r->quat;
    typedef Vec4* (Quaternion::*XAxisWithResult)(Vec4*);
    Vec4* ax = (q->*reinterpret_cast<XAxisWithResult>(static_cast<void (Quaternion::*)(float*)>(&Quaternion::GetXAxis)))(out);
    *(__m128*)&pos = _mm_add_ps(r->unk70, *(__m128*)ax);
    rig->SetPosition(&pos, 1.0f, 3);
    return true;
}
