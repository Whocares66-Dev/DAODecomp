#include "Multithreading/SynchSafePointer.h"
// Candidate for 0x004F4BC0 Graphics::MaterialStateOverride::PassBinding::PassBinding.

namespace Multithreading {
}

namespace Graphics {
namespace MaterialStateOverride {
class PassBinding {
public:
    void* unk0;
    Multithreading::SynchSafePointer<void> unk4;
    PassBinding();
};
}
}

// FUNCTION: 0x004F4BC0
Graphics::MaterialStateOverride::PassBinding::PassBinding()
    : unk0(0), unk4(0)
{
}
