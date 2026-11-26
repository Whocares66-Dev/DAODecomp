#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "Quaternion.h"

namespace Gff4 {
float __cdecl ReadFloat(void* base, int fieldOffset);
}

// FUNCTION: 0x007D9450
void EC::Cutscene::Actor::ActionPlayAnimation::AddExtendedGadAtEnd(float time)
{
    int positionCount;
    if (unkB4 != 0 && (int)unkB8 != -1) {
        positionCount = *(int*)(unkB4 + unkB8);
    } else {
        positionCount = 0;
    }
    int positionStart = positionCount - 3;
    float z = Gff4::ReadFloat((void* volatile&)unkB4, unkB8 + 4 + (positionStart + 2) * 4);
    float y = Gff4::ReadFloat((void*)unkB4, unkB8 + 4 + (positionStart + 1) * 4);
    AxisVector3 position;
    position.x = Gff4::ReadFloat((void*)unkB4, unkB8 + 4 + positionStart * 4);
    position.y = y;
    position.z = z;

    int rotationCount;
    if (unkBC != 0 && (int)unkC0 != -1) {
        rotationCount = *(int*)(unkBC + unkC0);
    } else {
        rotationCount = 0;
    }
    int rotationStart = rotationCount - 4;
    Quaternion rotation;
    rotation.x = Gff4::ReadFloat((void* volatile&)unkBC, unkC0 + 4 + rotationStart * 4);
    rotation.y = Gff4::ReadFloat((void*)unkBC, unkC0 + 4 + (rotationStart + 1) * 4);
    rotation.z = Gff4::ReadFloat((void*)unkBC, unkC0 + 4 + (rotationStart + 2) * 4);
    rotation.w = Gff4::ReadFloat((void*)unkBC, unkC0 + 4 + (rotationStart + 3) * 4);

    RotateGadDelta(&position);
    float endTime = flag81 ? time : -1.0f;
    actor->AddExtendedGad(endTime, &position.x, &rotation.x, flag83);
}
