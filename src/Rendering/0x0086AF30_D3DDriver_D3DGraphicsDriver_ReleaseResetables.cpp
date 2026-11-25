#include "D3DDriver/D3DGraphicsDriver.h"
#include "ECBase/ECDynArray.h"
#include <d3d9.h>
#include "D3DDriver/D3DResetable.h"




// FUNCTION: 0x0086AF30
void D3DDriver::D3DGraphicsDriver::ReleaseResetables(bool unused)
{
    unsigned int count = resetables.size();
    for (unsigned int i = 0; i < count; ++i) {
        ((D3DResetable*)*resetables.GetOrDefault(i))->OnDeviceLost(reinterpret_cast<int>(device));
    }
    ApplyWindowStyle();
}
