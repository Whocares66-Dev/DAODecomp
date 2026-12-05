#include "PCH/GraphicsPCH.h"
#include <utility>
#include "GraphicsStructures/StreamData.h"
#include <vector>
#include "ECBase/ECString.h"
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "WideStringStream.h"
#include <istream>

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<unsigned short> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

// FUNCTION: 0x0059D260
template <>
inline __declspec(noinline) void ECBase::ECDynArray<GraphicsStructures::StreamData *>::DeleteAll(bool freeStorage)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete std::vector<GraphicsStructures::StreamData *>::operator[](i);
    }
    if (freeStorage)
    {
        clear();
        std::vector<GraphicsStructures::StreamData *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

extern __declspec(selectany) void (
    ECBase::ECDynArray<GraphicsStructures::StreamData *>::*const g_emit_StreamDataPtr_DeleteAll)(bool) =
    &ECBase::ECDynArray<GraphicsStructures::StreamData *>::DeleteAll;

// FUNCTION: 0x005B3AF0
int __cdecl GraphicsStructures::ParseVertexSemantic(ECBase::ECString *semanticName)
{
    ECBase::ECString *s = semanticName;
    if (s->EqualsNoCase(L"POSITION"))
        return 0;
    if (s->EqualsNoCase(L"BLENDWEIGHT"))
        return 1;
    if (s->EqualsNoCase(L"BLENDINDICES"))
        return 2;
    if (s->EqualsNoCase(L"NORMAL"))
        return 3;
    if (s->EqualsNoCase(L"PSIZE"))
        return 4;
    if (s->EqualsNoCase(L"TEXCOORD"))
        return 5;
    if (s->EqualsNoCase(L"TANGENT"))
        return 6;
    if (s->EqualsNoCase(L"BINORMAL"))
        return 7;
    if (s->EqualsNoCase(L"TESSFACTOR"))
        return 8;
    if (s->EqualsNoCase(L"POSITIONT"))
        return 9;
    if (s->EqualsNoCase(L"COLOR"))
        return 10;
    if (s->EqualsNoCase(L"FOG"))
        return 11;
    if (s->EqualsNoCase(L"DEPTH"))
        return 12;
    char cVar1 = s->EqualsNoCase(L"SAMPLE");
    return cVar1 != 0 ? 13 : -1;
}

// FUNCTION: 0x005B3C40
int __cdecl GraphicsStructures::ParseVertexElementType(ECBase::ECString *typeName)
{
    ECBase::ECString *s = typeName;
    if (s->EqualsNoCase(L"FLOAT1"))
        return 0;
    if (s->EqualsNoCase(L"FLOAT2"))
        return 1;
    if (s->EqualsNoCase(L"FLOAT3"))
        return 2;
    if (s->EqualsNoCase(L"FLOAT4"))
        return 3;
    if (s->EqualsNoCase(L"COLOR"))
        return 4;
    if (s->EqualsNoCase(L"UBYTE4"))
        return 5;
    if (s->EqualsNoCase(L"SHORT2"))
        return 6;
    if (s->EqualsNoCase(L"SHORT4"))
        return 7;
    if (s->EqualsNoCase(L"UBYTE4N"))
        return 8;
    if (s->EqualsNoCase(L"SHORT2N"))
        return 9;
    if (s->EqualsNoCase(L"SHORT4N"))
        return 10;
    if (s->EqualsNoCase(L"USHORT2N"))
        return 0xb;
    if (s->EqualsNoCase(L"USHORT4N"))
        return 0xc;
    if (s->EqualsNoCase(L"UDEC3"))
        return 0xd;
    if (s->EqualsNoCase(L"DEC3N"))
        return 0xe;
    if (s->EqualsNoCase(L"FLOAT16_2"))
        return 0xf;
    if (s->EqualsNoCase(L"FLOAT16_4"))
        return 0x10;
    return -1;
}

// Candidate for 0x005B3DD0 GraphicsStructures::ParsePrimitiveType. Check:
// python tools/daocheck.py <this file> Put the declarations it needs above
// (classes, callees, globals), then the function.

// FUNCTION: 0x005B3DD0
int GraphicsStructures::ParsePrimitiveType(ECBase::ECString *primitiveType)
{
    ECBase::ECString *s = primitiveType;
    char r = s->EqualsNoCase(L"TRIANGLES");
    return (r != 0) - 1;
}

// FUNCTION: 0x005B3DF0
int GraphicsStructures::ParseIndexType(ECBase::ECString *indexType)
{
    ECBase::ECString *s = indexType;
    if (s->EqualsNoCase(L"Index32") != 0)
    {
        return 1;
    }
    char r = s->EqualsNoCase(L"Index16");
    return (r != 0) - 1;
}

// FUNCTION: 0x005B4DF0 std::vector<std::pair<std::basic_string<wchar_t>,std::basic_string<wchar_t>>>::size
template std::vector<std::pair<std::wstring, std::wstring> >::size_type std::vector<
    std::pair<std::wstring, std::wstring> >::size() const;
