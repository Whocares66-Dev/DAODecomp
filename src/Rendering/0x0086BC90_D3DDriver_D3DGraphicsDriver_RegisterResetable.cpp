#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include <vector>


namespace Multithreading {

}

namespace D3DDriver {
class D3DResetable;

class D3DGraphicsDriver {
public:
    int pad0[0x174 / 4];
    std::vector<unsigned int> resetables;
    Multithreading::Mutex resetablesMutex;
    void RegisterResetable(unsigned int resetable);
};
}

// FUNCTION: 0x0086BC90
void D3DDriver::D3DGraphicsDriver::RegisterResetable(unsigned int resetable)
{
    resetablesMutex.Lock(-1);
    resetables.push_back(resetable);
    resetablesMutex.Unlock();
}
