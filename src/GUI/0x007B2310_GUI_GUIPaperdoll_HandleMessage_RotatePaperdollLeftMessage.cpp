// Candidate for 0x007B2310 GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage.

// Isolate the renderer header's independent Vector4f declaration.
#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
__forceinline void* operator new(unsigned int, Quaternion* p) { return p; }



extern Eclipse::IGraphicsInternal* g_graphics;
extern const double DAT_00AE7118;

namespace GUI {
// keeps its own GUIPaperdoll: C2757 'Graphics' : a symbol with this name already exists and therefore this name cannot be used as a namespace name
class GUIPaperdoll {
public:
    char pad0[0x11C];
    float field_0x11C;
    Quaternion field_0x120;
    void SetOrientation(float* q);
    bool HandleMessage_RotatePaperdollLeftMessage(void* msg);
};
}

// FUNCTION: 0x007B2310
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage(void* msg)
{
    float scale = (float)g_graphics->field48;
    float angle = (float)(scale * field_0x11C * DAT_00AE7118);
    Quaternion local20;
    Quaternion local10;
    Quaternion* quaternion = &field_0x120;
    Quaternion* t = Quaternion::FromYawPitchRoll(&local20, angle, 0.0f, 0.0f);
    Quaternion* r = Quaternion::Multiply(&local10, *quaternion, *t);
    quaternion->x = r->x;
    quaternion->y = r->y;
    quaternion->z = r->z;
    quaternion->w = r->w;
    SetOrientation(&quaternion->x);
    return true;
}
