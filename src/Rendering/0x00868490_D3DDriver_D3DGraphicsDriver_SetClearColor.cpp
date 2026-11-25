#include "D3DDriver/D3DGraphicsDriver.h"
namespace D3DDriver {

}

// FUNCTION: 0x00868490
void D3DDriver::D3DGraphicsDriver::SetClearColor(float r, float g, float b, float a)
{
    unsigned int ur = (unsigned int)(r * 255.0);
    unsigned int ua = (unsigned int)(a * 255.0);
    unsigned int ug = (unsigned int)(g * 255.0);
    unsigned int ub = (unsigned int)(b * 255.0);
    unsigned int v = (ur & 0xff) | ((ua & 0xff) << 8);
    v = (v << 8) | (ug & 0xff);
    v = (v << 8) | (ub & 0xff);
    clearColor = v;
}
