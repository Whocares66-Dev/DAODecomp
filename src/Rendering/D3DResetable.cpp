#include "../../include/D3DDriver/D3DResetable.h"

// From src/Rendering/0x00868050_D3DDriver_D3DResetable_IsLost.cpp
// FUNCTION: 0x00868050
bool D3DDriver::D3DResetable::IsLost()
{
    return unk8;
}

// From src/Rendering/0x0086DFD0_D3DDriver_D3DResetable_D3DResetable.cpp
// FUNCTION: 0x0086DFD0
D3DDriver::D3DResetable::D3DResetable(D3DGraphicsDriver* driver)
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
    if (this->registered) {
        this->driver->UnregisterResetable(this);
    }
}

// From src/Rendering/0x0086FF60_D3DDriver_D3DResetable_OnDeviceLost.cpp
// FUNCTION: 0x0086FF60
void D3DDriver::D3DResetable::OnDeviceLost(int unused)
{
    lost = true;
    if (d3dResource != 0) {
        d3dResource->Release();
    }
    d3dResource = 0;
}
