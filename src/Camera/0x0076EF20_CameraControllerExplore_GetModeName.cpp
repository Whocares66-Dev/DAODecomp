#include "ECBase/ECString.h"


class CameraControllerExplore {
public:
    ECBase::ECString GetModeName();
};

// FUNCTION: 0x0076EF20
ECBase::ECString CameraControllerExplore::GetModeName()
{
    return ECBase::ECString(L"Exploration Mode");
}
