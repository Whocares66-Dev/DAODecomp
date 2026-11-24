#include <windows.h>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)

#include "ECBase/ECString.h"

namespace Multithreading {
    class SynchSafePointer {
    public:
        void* object;
        int unk4;
        SynchSafePointer(void* object);
        void Release();
        ~SynchSafePointer() { Release(); }
    };
}

class CAppearance {
public:
    char pad0[0x1A8];
    unsigned char headPartVariation[6];  // +0x1A8
    char pad1[0x1E4 - 0x1A8 - 6];
    ResourceHandle morphRef;             // +0x1E4

    void ResetHead();
    void SetMorphName(const void* name);
};

static __forceinline void SetMorphNamed(CAppearance* self, const ECBase::ECString& name)
{
    self->SetMorphName(&name);
}

// FUNCTION: 0x0074BA60
void CAppearance::ResetHead()
{
    bool on = true;
    Multithreading::SynchSafePointer local(0);
    morphRef = reinterpret_cast<const ResourceHandle&>(local);
    SetMorphNamed(this, L"");
    headPartVariation[0] = on;
    headPartVariation[1] = on;
    headPartVariation[2] = on;
}
