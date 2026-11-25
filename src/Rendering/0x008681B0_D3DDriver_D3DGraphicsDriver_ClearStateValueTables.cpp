#include "D3DDriver/D3DGraphicsDriver.h"
namespace D3DDriver {

}

// FUNCTION: 0x008681B0
void D3DDriver::D3DGraphicsDriver::ClearStateValueTables()
{
    for (int i = 0; i < 0x33; ++i)
        renderStateValueTable[i] = 0;
    for (int i = 0; i < 11; ++i)
        samplerStateValueTable[i] = 0;
}
