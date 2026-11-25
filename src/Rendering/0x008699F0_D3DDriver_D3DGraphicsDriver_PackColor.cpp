#include "D3DDriver/D3DGraphicsDriver.h"
#include <dao_x87.h>



// FUNCTION: 0x008699F0
unsigned int D3DDriver::D3DGraphicsDriver::PackColor(const float* color)
{
    int a = DAO_FloatToInt(color[3]);
    int r = DAO_FloatToInt(color[0]);
    int g = DAO_FloatToInt(color[1]);
    int b = DAO_FloatToInt(color[2]);
    return ((((r & 0xff) | (a << 8)) << 8 | (g & 0xff)) << 8) | (b & 0xff);
}
