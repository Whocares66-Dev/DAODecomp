#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x00869B90
bool D3DDriver::D3DGraphicsDriver::SetDisplaySettings(const D3DDisplaySettings* settings)
{
    ::operator delete(parameterCopy);
    D3DDisplaySettings* p = (D3DDisplaySettings*)::operator new(0x48);
    parameterCopy = p;
    *p = *settings;
    return true;
}
