#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Core {
template <class T> class VectorBase {
public:
    int pad[4];
    template <class U> void VectorRemoveValue(U& value);
};
}

namespace D3DDriver {
class D3DResetable;
class D3DGraphicsDriver {
public:
    int pad0[0x174 / 4];
    Core::VectorBase<D3DResetable*> resetables;
    Multithreading::Mutex resetablesMutex;
    void UnregisterResetable(D3DResetable* resetable);
};
}

// FUNCTION: 0x0086B330
void D3DDriver::D3DGraphicsDriver::UnregisterResetable(D3DResetable* resetable)
{
    resetablesMutex.Lock(-1);
    resetables.VectorRemoveValue(resetable);
    resetablesMutex.Unlock();
}
