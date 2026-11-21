#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Renderer {
class MoviePlayerInternal {
public:
    char pad0[8];
    int mutexData;
    char pad1[0x44 - 12];
    bool cropToFill;
    void SetCropToFill(bool cover);
};
}

// FUNCTION: 0x004682D0
void Renderer::MoviePlayerInternal::SetCropToFill(bool cover)
{
    {
        Multithreading::ScopedLock lock(&mutexData, true);
        cropToFill = cover;
    }
}
