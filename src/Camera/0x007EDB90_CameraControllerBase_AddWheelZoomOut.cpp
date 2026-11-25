#include "Input.h"
#include "CameraControllerBase.h"
class Input;




// FUNCTION: 0x007EDB90
void CameraControllerBase::AddWheelZoomOut()
{
    int key = 0x17;
    if (!Input::Get()->IsDown(&key)) {
        wheelNotches = wheelNotches - 1;
    }
}
