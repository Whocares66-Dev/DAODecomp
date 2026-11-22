#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static int __stdcall ParseShapeType(void* typeName);
};

// FUNCTION: 0x00596C60
int __stdcall GraphicsStructures::ParseShapeType(void* typeName)
{
    ECBase::ECString* s = (ECBase::ECString*)typeName;
    if (s->EqualsNoCase(L"Box"))
        return 2;
    if (s->EqualsNoCase(L"Capsule"))
        return 3;
    if (s->EqualsNoCase(L"Sphere"))
        return 1;
    if (s->EqualsNoCase(L"Mesh"))
        return 5;
    return s->EqualsNoCase(L"Convex") ? 4 : -1;
}
