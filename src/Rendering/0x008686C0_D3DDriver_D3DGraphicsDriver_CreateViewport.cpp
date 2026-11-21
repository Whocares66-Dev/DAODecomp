#include "D3DDriver/D3DViewport.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {


class D3DGraphicsDriver {
public:
    int unk0;
    D3DViewport* CreateViewport();
};
}

// FUNCTION: 0x008686C0
D3DDriver::D3DViewport* D3DDriver::D3DGraphicsDriver::CreateViewport()
{
    return new D3DViewport();
}
