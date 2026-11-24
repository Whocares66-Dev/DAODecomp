#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

class CameraRig {
public:
    int pad0[0x70 / 4];
    __m128 unk70;
    int pad1[0x10 / 4];
    Quaternion quat;
    void SetPosition(Math::Vector4f* pos, float w, int mode);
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
    Math::Vector4f axis;
    Math::Vector4f pos;
    Math::Vector4f* out = &axis;
    CameraRig* r = rig;
    Quaternion* __restrict q = &r->quat;
    typedef Math::Vector4f* (Quaternion::*XAxisWithResult)(Math::Vector4f*);
    Math::Vector4f* ax = (q->*reinterpret_cast<XAxisWithResult>(static_cast<void (Quaternion::*)(float*)>(&Quaternion::GetXAxis)))(out);
    *(__m128*)&pos = _mm_add_ps(r->unk70, *(__m128*)ax);
    rig->SetPosition(&pos, 1.0f, 3);
    return true;
}
