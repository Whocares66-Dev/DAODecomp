// Candidate for 0x004F4BC0 Graphics::MaterialStateOverride::PassBinding::PassBinding.

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
};
}

namespace Graphics {
namespace MaterialStateOverride {
class PassBinding {
public:
    void* unk0;
    Multithreading::SynchSafePointer unk4;
    PassBinding();
};
}
}

// FUNCTION: 0x004F4BC0
Graphics::MaterialStateOverride::PassBinding::PassBinding()
    : unk0(0), unk4(0)
{
}
