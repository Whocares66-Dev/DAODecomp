// The original translation unit of the object 0x0069F5E0..0x0069F6A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "SoundEmitter.h"
#include "AnimBase.h"
#include "CameraRig.h"
#include "CommandParameterBlock.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"

// FUNCTION: 0x0069F5E0
void SoundEmitter::SetPosition(const Math::Vector4f *pos)
{
    if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&position), reinterpret_cast<const Vector3 *>(pos)))
    {
        position.v = pos->v;
        dirty = 1;
    }
}

// From src/Animation/0x0069F620_AnimBase_SetWeightRequest.cpp
// FUNCTION: 0x0069F620
void AnimBase::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
}

// FUNCTION: 0x0069F650
bool CameraRig::IsTrailCountdownRunning()
{
    return trailCountdown >= 0.0f;
}

// FUNCTION: 0x0069F670
CommandParameterBlock::CommandParameterBlock()
{
    speed = 1.0f;
    animationId = 0;
    playFlag = 0;
    animationType = 1;
}
