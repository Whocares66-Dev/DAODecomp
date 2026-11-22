#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static int __cdecl ParseVertexElementType(void* typeName);
};

// FUNCTION: 0x005B3C40
int __cdecl GraphicsStructures::ParseVertexElementType(void* typeName)
{
    ECBase::ECString* s = (ECBase::ECString*)typeName;
    if (s->EqualsNoCase(L"FLOAT1")) return 0;
    if (s->EqualsNoCase(L"FLOAT2")) return 1;
    if (s->EqualsNoCase(L"FLOAT3")) return 2;
    if (s->EqualsNoCase(L"FLOAT4")) return 3;
    if (s->EqualsNoCase(L"COLOR")) return 4;
    if (s->EqualsNoCase(L"UBYTE4")) return 5;
    if (s->EqualsNoCase(L"SHORT2")) return 6;
    if (s->EqualsNoCase(L"SHORT4")) return 7;
    if (s->EqualsNoCase(L"UBYTE4N")) return 8;
    if (s->EqualsNoCase(L"SHORT2N")) return 9;
    if (s->EqualsNoCase(L"SHORT4N")) return 10;
    if (s->EqualsNoCase(L"USHORT2N")) return 0xb;
    if (s->EqualsNoCase(L"USHORT4N")) return 0xc;
    if (s->EqualsNoCase(L"UDEC3")) return 0xd;
    if (s->EqualsNoCase(L"DEC3N")) return 0xe;
    if (s->EqualsNoCase(L"FLOAT16_2")) return 0xf;
    if (s->EqualsNoCase(L"FLOAT16_4")) return 0x10;
    return -1;
}
