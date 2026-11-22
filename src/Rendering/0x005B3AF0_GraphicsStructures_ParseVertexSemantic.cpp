#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static int __cdecl ParseVertexSemantic(void* semanticName);
};

// FUNCTION: 0x005B3AF0
int __cdecl GraphicsStructures::ParseVertexSemantic(void* semanticName)
{
    ECBase::ECString* s = (ECBase::ECString*)semanticName;
    if (s->EqualsNoCase(L"POSITION")) return 0;
    if (s->EqualsNoCase(L"BLENDWEIGHT")) return 1;
    if (s->EqualsNoCase(L"BLENDINDICES")) return 2;
    if (s->EqualsNoCase(L"NORMAL")) return 3;
    if (s->EqualsNoCase(L"PSIZE")) return 4;
    if (s->EqualsNoCase(L"TEXCOORD")) return 5;
    if (s->EqualsNoCase(L"TANGENT")) return 6;
    if (s->EqualsNoCase(L"BINORMAL")) return 7;
    if (s->EqualsNoCase(L"TESSFACTOR")) return 8;
    if (s->EqualsNoCase(L"POSITIONT")) return 9;
    if (s->EqualsNoCase(L"COLOR")) return 10;
    if (s->EqualsNoCase(L"FOG")) return 11;
    if (s->EqualsNoCase(L"DEPTH")) return 12;
    char cVar1 = s->EqualsNoCase(L"SAMPLE");
    return cVar1 != 0 ? 13 : -1;
}
