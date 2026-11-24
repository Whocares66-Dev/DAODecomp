#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}

namespace Renderer {
class Renderer {
public:
    int pad0[0x14 / 4];
    int unk14;
    void* GetTargetTexture(void* out);
};
}

// FUNCTION: 0x0045AD90
void* Renderer::Renderer::GetTargetTexture(void* out)
{
    volatile int dummy = 0;
    Multithreading::SynchSafePointer<void>* p = (Multithreading::SynchSafePointer<void>*)out;
    p->Multithreading::SynchSafePointer<void>::SynchSafePointer<void>(&unk14);
    return out;
}
