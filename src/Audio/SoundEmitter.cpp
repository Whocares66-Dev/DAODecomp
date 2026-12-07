#include "PCH/GamePCH.h"
#include "CameraRig.h"

// FUNCTION: 0x0069F650
bool CameraRig::IsTrailCountdownRunning()
{
    return trailCountdown >= 0.0f;
}
