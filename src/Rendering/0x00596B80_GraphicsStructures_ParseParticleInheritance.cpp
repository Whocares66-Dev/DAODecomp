#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static int __stdcall ParseParticleInheritance(void* name);
};

// FUNCTION: 0x00596B80
int __stdcall GraphicsStructures::ParseParticleInheritance(void* name)
{
    ECBase::ECString* s = (ECBase::ECString*)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"InheritFromEmitter"))
        return 1;
    if (s->EqualsNoCase(L"InheritFromParent"))
        return 2;
    if (s->EqualsNoCase(L"InheritFromObjectBase"))
        return 3;
    if (s->EqualsNoCase(L"InheritFromParentToolsetHack"))
        return 4;
    return s->EqualsNoCase(L"InheritFromObjectBaseToolsetHack") ? 5 : 0;
}
