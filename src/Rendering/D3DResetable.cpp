#include "D3DDriver/D3DResetableRegistration.h"
#include "../../include/D3DDriver/D3DResetable.h"

// From src/Rendering/0x00868050_D3DDriver_D3DResetable_IsLost.cpp
// FUNCTION: 0x00868050
bool D3DDriver::D3DResetable::IsLost()
{
    return lost;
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
    // 0x0086FF60 is shared by the index/vertex stream and vertex shader tables.
    // Their resource handle lies at +0x10 from the reset subobject, beyond the
    // 12-byte base. Keep this folded implementation without enlarging the base.
    IDirect3DResource9*& d3dResource = *reinterpret_cast<IDirect3DResource9**>(reinterpret_cast<char*>(this) + 0x10);
    IDirect3DResource9* resource = d3dResource;
    lost = true;
    if (resource != 0) {
        resource->Release();
    }
    d3dResource = 0;
}
