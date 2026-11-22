#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static int __stdcall ParseOrientationBehavior(void* name);
};

// FUNCTION: 0x00596B00
int __stdcall GraphicsStructures::ParseOrientationBehavior(void* name)
{
    ECBase::ECString* s = (ECBase::ECString*)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"BillboardToEmitterZ"))
        return 1;
    if (s->EqualsNoCase(L"BillboardToWorldZ"))
        return 2;
    if (s->EqualsNoCase(L"AlignedToParticleDirection"))
        return 3;
    return s->EqualsNoCase(L"AlignedToWorldZ") ? 4 : 0;
}
