#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static unsigned char __stdcall ParseFlipbookType(void* name);
};

// FUNCTION: 0x00596AC0
unsigned char __stdcall GraphicsStructures::ParseFlipbookType(void* name)
{
    ECBase::ECString* s = (ECBase::ECString*)name;
    unsigned char r = 0;
    if (s->EqualsNoCase(L"ContactSheet")) {
        r = 1;
    } else if (s->EqualsNoCase(L"Volume")) {
        r = 2;
    }
    return r;
}
