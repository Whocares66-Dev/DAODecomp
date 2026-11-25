#include "Input.h"
// Candidate for 0x007EDB60 CameraControllerBase::AddWheelZoomIn. Check: python tools/daocheck.py <this file>

#include "CameraControllerBase.h"



// FUNCTION: 0x007EDB60
void CameraControllerBase::AddWheelZoomIn()
{
    int code = 0x17;
    if (!Input::Get()->IsDown(&code)) {
        wheelNotches++;
    }
}
