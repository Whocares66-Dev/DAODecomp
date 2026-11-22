#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static int __stdcall ParseClothAttachmentType(void* typeName);
};

// FUNCTION: 0x00596DF0
int __stdcall GraphicsStructures::ParseClothAttachmentType(void* typeName)
{
    ECBase::ECString* s = (ECBase::ECString*)typeName;
    if (s->EqualsNoCase(L"CollidingShapes")) {
        return 1;
    }
    if (s->EqualsNoCase(L"Shape")) {
        return 2;
    }
    return s->EqualsNoCase(L"Vertex") ? 3 : 0;
}
