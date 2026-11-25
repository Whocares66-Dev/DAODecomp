#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DViewport.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

}

// FUNCTION: 0x008686C0
Graphics::IViewport* D3DDriver::D3DGraphicsDriver::CreateViewport()
{
    return new D3DViewport();
}
