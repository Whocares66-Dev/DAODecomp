#include "../../include/CameraRigBehaviour.h"

// From src/Camera/0x006C23F0_CameraRigBehaviour_CameraRigBehaviour.cpp
// FUNCTION: 0x006C23F0
CameraRigBehaviour::CameraRigBehaviour()
{
    targetOrOffset.x = 0.0f;
    targetOrOffset.y = 0.0f;
    targetOrOffset.z = 0.0f;
    startOrFocus.x = 0.0f;
    startOrFocus.y = 0.0f;
    startOrFocus.z = 0.0f;
    farRadius = 0.0f;
    yaw = 0.0f;
    pitch = 0.0f;
    closeRadius = 0.0f;
    unk44 = 0.0f;
    closePitch = 0.0f;
    focus.x = 0.0f;
    focus.y = 0.0f;
    focus.z = 0.0f;
    targetOrientation.x = 0.0f;
    targetOrientation.y = 0.0f;
    targetOrientation.z = 0.0f;
    targetOrientation.w = 1.0f;
    startOrientation.w = 1.0f;
    startOrientation.x = 0.0f;
    startOrientation.y = 0.0f;
    startOrientation.z = 0.0f;
}
