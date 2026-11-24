// Candidate for 0x007B23A0 GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage.

#include "Quaternion.h"  // verified class header (tools/adopt.py)
struct GraphicsDevice {
    char pad0[0x48];
    double f48;
};
extern GraphicsDevice* g_graphics;

namespace GUI {
}
#define DAOH_HAS_Quaternion
#define DAOH_NOUNION
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007B23A0
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage(void* msg)
{
    Quaternion qa;
    float a = (float)g_graphics->f48;
    Quaternion* quat = &field_0x120;
    float yaw = (float)(-a * unk11c * 0.0010000000474974513);
    Quaternion* r = Quaternion::FromYawPitchRoll(&qa, yaw, 0.0f, 0.0f);
    Quaternion product;
    Quaternion* p = Quaternion::Multiply(&product, *quat, *r);
    quat->x = p->x;
    quat->y = p->y;
    quat->z = p->z;
    quat->w = p->w;
    SetOrientation(quat);
    return true;
}
