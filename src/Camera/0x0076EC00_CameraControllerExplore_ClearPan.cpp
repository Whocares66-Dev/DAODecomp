#include "CameraControllerExplore.h"
#include "Math/Vector4f.h"


// FUNCTION: 0x0076EC00
void CameraControllerExplore::ClearPan()
{
    panOffset.x = 0.0f;
    panOffset.y = 0.0f;
    panOffset.z = 0.0f;
    dragPanOffset.x = 0.0f;
    dragPanOffset.y = 0.0f;
    dragPanOffset.z = 0.0f;
}
