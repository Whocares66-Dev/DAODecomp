#include <utility>
#include "GraphicsStructures/StreamData.h"
#include <vector>
#include "ECBase/ECString.h"
#include "WideStringStream.h"
#include <istream>

// From src/Rendering/0x00599E90_GraphicsStructures_StreamData_StreamData.cpp
// FUNCTION: 0x00599E90
GraphicsStructures::StreamData::~StreamData()
{
}

namespace GraphicsStructures
{
void __fastcall DeleteAllStreamData(std::vector<StreamData *> &indices, void *, bool freeStorage);
}

// FUNCTION: 0x0059D260
void __fastcall GraphicsStructures::DeleteAllStreamData(std::vector<StreamData *> &indices, void *, bool freeStorage)
{
    unsigned int count = (unsigned int)indices.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete indices[i];
    }
    if (freeStorage)
    {
        indices.clear();
        std::vector<StreamData *>().swap(indices);
    }
    else
    {
        indices.resize(0, 0);
    }
}

namespace GraphicsStructures
{
int __cdecl ParseVertexSemantic(void *semanticName);
}

// FUNCTION: 0x005B3AF0
int __cdecl GraphicsStructures::ParseVertexSemantic(void *semanticName)
{
    ECBase::ECString *s = (ECBase::ECString *)semanticName;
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

namespace GraphicsStructures
{
int __cdecl ParseVertexElementType(void *typeName);
}

// FUNCTION: 0x005B3C40
int __cdecl GraphicsStructures::ParseVertexElementType(void *typeName)
{
    ECBase::ECString *s = (ECBase::ECString *)typeName;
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

namespace GraphicsStructures
{
int ParsePrimitiveType(void *primitiveType);
}

// FUNCTION: 0x005B3DD0
int GraphicsStructures::ParsePrimitiveType(void *primitiveType)
{
    ECBase::ECString *s = (ECBase::ECString *)primitiveType;
    char r = s->EqualsNoCase(L"TRIANGLES");
    return (r != 0) - 1;
}

namespace GraphicsStructures
{
int ParseIndexType(void *indexType);
}

// FUNCTION: 0x005B3DF0
int GraphicsStructures::ParseIndexType(void *indexType)
{
    ECBase::ECString *s = (ECBase::ECString *)indexType;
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

namespace GraphicsStructures
{
void __stdcall ReadVector3FromStream(WideStringStream *stream, float *out);
}

// FUNCTION: 0x005B4060
void __stdcall GraphicsStructures::ReadVector3FromStream(WideStringStream *stream, float *out)
{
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

namespace GraphicsStructures
{
void __stdcall ReadMatrix4FromStream(WideStringStream *stream, float *out);
}

// FUNCTION: 0x005B40E0
void __stdcall GraphicsStructures::ReadMatrix4FromStream(WideStringStream *stream, float *out)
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

namespace GraphicsStructures
{

// FUNCTION: 0x005B4120
void __stdcall ReadIntAndVector3FromStream(std::wistream *stream, void *out)
{
    float *f = (float *)out;
    *stream >> *(unsigned int *)out;
    *stream >> f[1];
    *stream >> f[2];
    *stream >> f[3];
}

} // namespace GraphicsStructures

namespace GraphicsStructures
{
void __stdcall ReadIntListFromStream(WideStringStream *stream, std::vector<unsigned int> *v);
}

// FUNCTION: 0x005B4160
void __stdcall GraphicsStructures::ReadIntListFromStream(WideStringStream *stream, std::vector<unsigned int> *v)
{
    unsigned int value;
    while (!stream->AtEnd())
    {
        stream->stream >> value;
        v->push_back(value);
    }
}

namespace GraphicsStructures
{
void __stdcall ReadFloatListFromStream(WideStringStream *stream, std::vector<float> *v);
}

// FUNCTION: 0x005B4200
void __stdcall GraphicsStructures::ReadFloatListFromStream(WideStringStream *stream, std::vector<float> *v)
{
    float value;
    while (!stream->AtEnd())
    {
        stream->stream >> value;
        v->push_back(value);
    }
}

namespace GraphicsStructures
{

// FUNCTION: 0x005B42A0
void __stdcall ReadUShortListFromStream(WideStringStream *stream, std::vector<unsigned short> *v)
{
    unsigned short value;
    while (!stream->AtEnd())
    {
        stream->stream >> value;
        v->push_back(value);
    }
}

} // namespace GraphicsStructures

namespace GraphicsStructures
{
void __stdcall ReadFloatsFromStream(std::wistream *stream, int count, float *out);
}

// FUNCTION: 0x005B47C0
void __stdcall GraphicsStructures::ReadFloatsFromStream(std::wistream *stream, int count, float *out)
{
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
