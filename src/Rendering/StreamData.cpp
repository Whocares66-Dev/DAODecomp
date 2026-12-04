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

// From src/Rendering/0x00599E90_GraphicsStructures_StreamData_StreamData.cpp
// FUNCTION: 0x00599E90
GraphicsStructures::StreamData::~StreamData()
{
}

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

// From src/Rendering/0x005B3FC0_GraphicsStructures_StreamData_StreamData.cpp
// FUNCTION: 0x005B3FC0
GraphicsStructures::StreamData::StreamData()
    : kind(0), semantic(-1), elementType(-1), indexType(-1), count(0), primitiveType(0), instance(0), looping(0),
      frequency(1)
{
}

// FUNCTION: 0x005B4060
void GraphicsStructures::XMLToGff4Converter::ReadVector3FromStream(void *streamPtr, float *out)
{
    WideStringStream *stream = static_cast<WideStringStream *>(streamPtr);
    int i = 0;
    float *v = out;
    do
    {
        if (stream->AtEnd())
            break;
        stream->stream >> *v;
        i = i + 1;
        v = v + 1;
    } while (i < 3);
    out[3] = 0.0f;
}

// FUNCTION: 0x005B40E0
void GraphicsStructures::XMLToGff4Converter::ReadMatrix4FromStream(WideStringStream *stream, float *out)
{
    float *p = out;
    int i = 0;
    do
    {
        if (stream->AtEnd())
        {
            return;
        }
        stream->stream >> *p;
        ++i;
        ++p;
    } while (i < 0x10);
}

// FUNCTION: 0x005B4120
void GraphicsStructures::XMLToGff4Converter::ReadIntAndVector3FromStream(void *streamPtr, void *out)
{
    std::wistream *stream = static_cast<std::wistream *>(streamPtr);
    float *f = (float *)out;
    *stream >> *(unsigned int *)out;
    *stream >> f[1];
    *stream >> f[2];
    *stream >> f[3];
}

// FUNCTION: 0x005B4160
void GraphicsStructures::XMLToGff4Converter::ReadIntListFromStream(WideStringStream *stream, void *listPtr)
{
    std::vector<unsigned int> *v = static_cast<std::vector<unsigned int> *>(listPtr);
    unsigned int value;
    while (!stream->AtEnd())
    {
        stream->stream >> value;
        v->push_back(value);
    }
}

// FUNCTION: 0x005B4200
void GraphicsStructures::XMLToGff4Converter::ReadFloatListFromStream(WideStringStream *stream, void *listPtr)
{
    std::vector<float> *v = static_cast<std::vector<float> *>(listPtr);
    float value;
    while (!stream->AtEnd())
    {
        stream->stream >> value;
        v->push_back(value);
    }
}

// FUNCTION: 0x005B42A0
void GraphicsStructures::XMLToGff4Converter::ReadUShortListFromStream(WideStringStream *stream, void *listPtr)
{
    std::vector<unsigned short> *v = static_cast<std::vector<unsigned short> *>(listPtr);
    unsigned short value;
    while (!stream->AtEnd())
    {
        stream->stream >> value;
        v->push_back(value);
    }
}

// FUNCTION: 0x005B47C0
void GraphicsStructures::XMLToGff4Converter::ReadFloatsFromStream(void *streamPtr, int count, float *out)
{
    std::wistream *stream = static_cast<std::wistream *>(streamPtr);
    int n = count;
    if (n > 0)
    {
        float *p = out;
        do
        {
            *stream >> *p;
            p += 1;
        } while (--n != 0);
    }
}

// FUNCTION: 0x005B4DF0 std::vector<std::pair<std::basic_string<wchar_t>,std::basic_string<wchar_t>>>::size
template std::vector<std::pair<std::wstring, std::wstring> >::size_type std::vector<
    std::pair<std::wstring, std::wstring> >::size() const;
