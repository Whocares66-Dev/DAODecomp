// Candidate for 0x005752D0 GraphicsStructures::GraphicsStructuresManager::ReleaseLightState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Renderer/LightStatePool.h"  // verified class header (tools/adopt.py)
namespace Renderer {

}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    int pad0[0xb0 / 4];
    Renderer::LightStatePool lightStatePool;
    void ReleaseLightState(void* lightState);
};
}

// FUNCTION: 0x005752D0
void GraphicsStructures::GraphicsStructuresManager::ReleaseLightState(void* lightState)
{
    lightStatePool.Release(&lightState);
}
