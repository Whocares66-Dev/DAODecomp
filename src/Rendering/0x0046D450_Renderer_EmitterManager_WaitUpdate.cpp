#include "ECBase/ECDynArray.h"
namespace Multithreading {
class TaskGroup {
public:
    int pad[0xD];
    void Wait();
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    bool UnlockSplatBuffer();
};
void UnlockParticleVertexPools();
}

namespace Renderer {
}

namespace Renderer {
class EmitterManager {
public:
    static int s_updateEnabled;
    void WaitForUpdate();
private:
    int pad0[3];
    Multithreading::TaskGroup taskGroup;
    int pad1[4];
    ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter*> splatEmitters;
    bool lockSplatBuffers;
};
}

// FUNCTION: 0x0046D450
void Renderer::EmitterManager::WaitForUpdate()
{
    if (s_updateEnabled != 0) {
        taskGroup.Wait();
        if (lockSplatBuffers) {
            GraphicsStructures::UnlockParticleVertexPools();
            unsigned count = splatEmitters.size();
            for (unsigned i = 0; i < count; ++i) {
                splatEmitters[i]->UnlockSplatBuffer();
            }
        }
    }
}
