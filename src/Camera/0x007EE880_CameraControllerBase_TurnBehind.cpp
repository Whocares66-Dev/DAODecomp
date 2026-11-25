#include "CameraRig.h"
#include "CameraControllerBase.h"
#include "Math/Vector3.h"

namespace Angle {
float Wrap(float angle, float lo, float hi);
}


extern double DAT_00B10808;
extern float DAT_00AF2670;
extern double DAT_00AF14C0;


// FUNCTION: 0x007EE880
void CameraControllerBase::TurnBehind(unsigned int id)
{
    void* c = FindCreature(id);
    if (c != 0) {
        float yaw = Angle::Wrap((float)(Vector3::ToAngle(*(Vector3*)((char*)c + 0x130)) + DAT_00B10808), 0.0f, DAT_00AF2670);
        rig->SetYaw((float)(yaw * DAT_00AF14C0));
    }
}
