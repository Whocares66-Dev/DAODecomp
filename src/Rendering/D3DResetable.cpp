#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DResetable.h"

// From src/Rendering/0x00868050_D3DDriver_D3DResetable_IsLost.cpp
// FUNCTION: 0x00868050
bool D3DDriver::D3DResetable::IsLost()
{
    return lost;
}

// From src/Rendering/0x0086DFD0_D3DDriver_D3DResetable_D3DResetable.cpp
// FUNCTION: 0x0086DFD0
D3DDriver::D3DResetable::D3DResetable(D3DGraphicsDriver *driver)
{
    this->driver = driver;
    this->lost = false;
    this->registered = true;
    driver->RegisterResetable(this);
}

// From src/Rendering/0x0086E000_D3DDriver_D3DResetable_D3DResetable.cpp
// FUNCTION: 0x0086E000
D3DDriver::D3DResetable::~D3DResetable()
{
    if (this->registered)
    {
        this->driver->UnregisterResetable(this);
    }
}

// FUNCTION: 0x00868040
void D3DDriver::D3DResetable::ReleaseForReset(int unused)
{
    OnDeviceLost(unused);
}
