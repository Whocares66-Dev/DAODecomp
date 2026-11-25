#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x00869A60
bool D3DDriver::D3DGraphicsDriver::HasDisplaySettingsChanged(const D3DDisplaySettings* settings)
{
    const D3DDisplaySettings* p = parameterCopy;
    if (settings->unk0 == p->unk0 && settings->unk4 == p->unk4 && settings->unkC == p->unkC)
        return false;
    return true;
}
