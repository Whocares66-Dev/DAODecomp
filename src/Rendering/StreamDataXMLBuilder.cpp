#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "dao_x87.h"
#include "WideStringStream.h"
#include <stdlib.h>
#include <wchar.h>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"

template <> std::wistream &std::wistream::get(wchar_t &ch);

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *, const float *, unsigned int);
}

typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > StreamAttrMap;

namespace GraphicsStructures
{
int __cdecl ParseVertexElement(const wchar_t *text, int declType, unsigned char *out);
int __cdecl ParseIndexList(const wchar_t *text, int indexType, void *out);
} // namespace GraphicsStructures

namespace D3DDriver
{
unsigned int __cdecl GetVertexElementTypeSize(int type);
}

bool GraphicsStructures::StreamDataXMLBuilder::s_fullPrecisionPositions;

namespace ECBase
{
static __forceinline bool operator!=(ECString &a, const ECString &b)
{
    return a.operator!=(const_cast<ECString *>(&b));
}
} // namespace ECBase

static __forceinline bool StreamStringEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator==(b);
}

static __forceinline bool StreamStringNotEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator!=(b);
}

static __forceinline bool StreamAttrFound(StreamAttrMap &m, const ECBase::ECString &k)
{
    StreamAttrMap::iterator e = m.end();
    StreamAttrMap::iterator i = m.lower_bound(k);
    return i != e;
}

static __forceinline bool StreamAttrContains(StreamAttrMap &m, const ECBase::ECString &k)
{
    return !m.empty() && StreamAttrFound(m, k);
}

namespace GraphicsStructures
{
__forceinline const XMLBuilder &InitializeXMLBuilder(XMLBuilder *builder)
{
    builder->builderKind = 4;
    return *builder;
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{

// FUNCTION: 0x0057F4C0
int __cdecl ParseFloatList(const wchar_t *text, float *out, int stride)
{
    float *cur = out;
    int count;
    wchar_t buf[128];
    const wchar_t *walk = text;
    const wchar_t *src = text;
    bool inNum = false;
    buf[0] = 0;
    memset(buf + 1, 0, 254);
    wchar_t c = *text;
    count = 0;
    while (c)
    {
        bool isNum = (c >= L'0' && c <= L'9') || c == L'-' || c == L'+' || c == L'.' || c == L'e' || c == L'E';
        if (isNum)
        {
            if (!inNum)
            {
                inNum = true;
                src = walk;
            }
        }
        if ((!isNum && inNum) || (isNum && !walk[1]))
        {
            int n = walk - src;
            if (n >= 127)
                n = 127;
            memcpy(buf, src, n * 2);
            buf[n] = 0;
            double d = _wtof(buf);
            *cur = (float)d;
            ++count;
            ++cur;
            inNum = false;
        }
        c = *++walk;
    }
    int rem = count % stride;
    if (rem > 0)
    {
        wprintf(L"Incorrect num of floats in input buffer!");
        cur -= rem;
    }
    return (char *)cur - (char *)out;
}

// FUNCTION: 0x005802C0
int __cdecl ParseIndexList(const wchar_t *text, int indexType, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int n = 0;

    for (;;)
    {
        char c = (char)ss.AtEnd();
        while (c == 0)
        {
            int d = iswdigit(ss.Peek());
            if (d != 0)
                break;
            wchar_t ch;
            ss.stream.get(ch);
            c = (char)ss.AtEnd();
        }
        c = (char)ss.AtEnd();
        if (c == 1)
        {
            n = n * ((indexType != 0) ? 4 : 2);
            return n;
        }
        if (indexType == 0)
        {
            unsigned short v;
            ss.stream >> v;
            ((unsigned short *)out)[n] = v;
            n = n + 1;
        }
        else
        {
            if (indexType == 1)
            {
                unsigned int u;
                ss.stream >> u;
                ((unsigned int *)out)[n] = u;
            }
            n = n + 1;
        }
    }
}

// FUNCTION: 0x00580410
int __cdecl ParseVertexD3DColor(void *text, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t *)text;
    int count = 0;
    for (;;)
    {
        float a, r, g, b;
        wchar_t ch;
        if (ss.AtEnd() == 0)
        {
            do
            {
                if (iswdigit(ss.Peek()) != 0 || (wchar_t)ss.Peek() == L'.')
                    break;
                ss.stream.get(ch);
            } while (ss.AtEnd() == 0);
        }
        if (ss.AtEnd() == 1)
        {
            return count * 4;
        }
        ss.stream >> r;
        ss.stream >> g;
        ss.stream >> b;
        ss.stream >> a;
        unsigned int ia = DAO_FloatToInt(a);
        unsigned int ir = DAO_FloatToInt(r);
        unsigned int ig = DAO_FloatToInt(g);
        unsigned int ib = DAO_FloatToInt(b);
        ((unsigned int *)out)[count] = (((((ir & 0xff) | (ia << 8)) << 8) | (ig & 0xff)) << 8) | (ib & 0xff);
        count++;
    }
}

// FUNCTION: 0x005805A0
int __cdecl ParseVertexUDec3(void *text, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t *)text;
    int count = 0;
    for (;;)
    {
        if (ss.AtEnd() == 0)
        {
            do
            {
                if (iswdigit(ss.Peek()) != 0 || (wchar_t)ss.Peek() == L'.')
                    break;
                wchar_t ch;
                ss.stream.get(ch);
            } while (ss.AtEnd() == 0);
        }
        if (ss.AtEnd() == 1)
        {
            return count * 4;
        }
        int p = 0, q = 0, r = 0;
        ss.stream >> p;
        ss.stream >> q;
        ss.stream >> r;
        ((int *)out)[count] = ((((r & 0x3ff) << 10) | (q & 0x3ff)) << 10) | (p & 0x3ff);
        count++;
    }
}

// FUNCTION: 0x00580720
int __cdecl ParseVertexFloat16(const wchar_t *text, void *out, int count)
{
    int n;
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int i = count;
    n = 0;
    for (;;)
    {
        while (!ss.AtEnd())
        {
            if (iswdigit(ss.Peek()) || (wchar_t)ss.Peek() == L'.' || (wchar_t)ss.Peek() == L'-')
            {
                break;
            }
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
        {
            return n * i * 2;
        }
        int bytes;
        if (i > 0)
        {
            unsigned short *p = static_cast<unsigned short *>(out);
            do
            {
                float value;
                ss.stream >> value;
                Math::FloatsToHalfFloats(p, &value, 1);
                ++p;
            } while (--i);
            i = static_cast<volatile int &>(count);
            bytes = i * 2;
        }
        else
        {
            bytes = i * 2;
        }
        ++n;
        out = static_cast<char *>(out) + bytes;
    }
}

// FUNCTION: 0x00580890
int __cdecl ParseVertexInt16(const wchar_t *text, void *out, int count)
{
    int n;
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int i = count;
    n = 0;
    for (;;)
    {
        while (!ss.AtEnd())
        {
            if (iswdigit(ss.Peek()) || (wchar_t)ss.Peek() == L'.' || (wchar_t)ss.Peek() == L'-')
            {
                break;
            }
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
        {
            return n * i * 2;
        }
        int bytes;
        if (i > 0)
        {
            short *p = static_cast<short *>(out);
            do
            {
                short value;
                ss.stream >> value;
                *p++ = value;
            } while (--i);
            i = static_cast<volatile int &>(count);
            bytes = i * 2;
        }
        else
        {
            bytes = i * 2;
        }
        ++n;
        out = static_cast<char *>(out) + bytes;
    }
}

// FUNCTION: 0x005809F0
int __cdecl ParseVertexByte4(void *volatile text, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t *)text;
    int count = 0;
    for (;;)
    {
        while (ss.AtEnd() == 0)
        {
            if (iswdigit(ss.Peek()) || (short)ss.Peek() == 0x2e)
                break;
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
            return count * 4;
        int i = 0;
        do
        {
            unsigned short v;
            ss.stream >> v;
            ((unsigned char *)out)[count * 4 + i] = (unsigned char)v;
            i++;
        } while (i < 4);
        count++;
    }
}

// FUNCTION: 0x00580FB0
int __cdecl ParseVertexElement(const wchar_t *text, int declType, unsigned char *out)
{
    switch (declType)
    {
    case 0:
        return ParseFloatList(text, reinterpret_cast<float *>(out), 1);
    case 1:
        return ParseFloatList(text, reinterpret_cast<float *>(out), 2);
    case 2:
        return ParseFloatList(text, reinterpret_cast<float *>(out), 3);
    case 3:
        return ParseFloatList(text, reinterpret_cast<float *>(out), 4);
    case 4:
        return ParseVertexD3DColor(const_cast<wchar_t *>(text), out);
    case 5:
    case 8:
        return ParseVertexByte4(const_cast<wchar_t *>(text), out);
    case 6:
    case 9:
        return ParseVertexInt16(text, out, 2);
    case 7:
    case 10:
        return ParseVertexInt16(text, out, 4);
    default:
        return 0;
    case 0xd:
    case 0xe:
        return ParseVertexUDec3(const_cast<wchar_t *>(text), out);
    case 0xf:
        return ParseVertexFloat16(text, out, 2);
    case 0x10:
        return ParseVertexFloat16(text, out, 4);
    }
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x00586B20_GraphicsStructures_StreamDataXMLBuilder_EndElement.cpp
// FUNCTION: 0x00586B20
void GraphicsStructures::StreamDataXMLBuilder::EndElement(const wchar_t *name)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        Finish();
    }
}

// From
// src/Rendering/0x00586B50_GraphicsStructures_StreamDataXMLBuilder_ParseDataType.cpp
// FUNCTION: 0x00586B50
int GraphicsStructures::StreamDataXMLBuilder::ParseDataType(const wchar_t *name)
{
    if (_wcsicmp(name, L"FLOAT1") == 0)
    {
        return 0;
    }
    if (_wcsicmp(name, L"FLOAT2") == 0)
    {
        return 1;
    }
    if (_wcsicmp(name, L"FLOAT3") == 0)
    {
        return 2;
    }
    if (_wcsicmp(name, L"FLOAT4") == 0)
    {
        return 3;
    }
    if (_wcsicmp(name, L"COLOR") == 0)
    {
        return 4;
    }
    if (_wcsicmp(name, L"UBYTE4") == 0)
    {
        return 5;
    }
    if (_wcsicmp(name, L"SHORT2") == 0)
    {
        return 6;
    }
    if (_wcsicmp(name, L"SHORT4") == 0)
    {
        return 7;
    }
    if (_wcsicmp(name, L"UBYTE4N") == 0)
    {
        return 8;
    }
    if (_wcsicmp(name, L"SHORT2N") == 0)
    {
        return 9;
    }
    if (_wcsicmp(name, L"SHORT4N") == 0)
    {
        return 10;
    }
    if (_wcsicmp(name, L"USHORT2N") == 0)
    {
        return 11;
    }
    if (_wcsicmp(name, L"USHORT4N") == 0)
    {
        return 12;
    }
    if (_wcsicmp(name, L"UDEC3") == 0)
    {
        return 13;
    }
    if (_wcsicmp(name, L"DEC3N") == 0)
    {
        return 14;
    }
    if (_wcsicmp(name, L"FLOAT16_2") == 0)
    {
        return 15;
    }
    return _wcsicmp(name, L"FLOAT16_4") == 0 ? 16 : -1;
}

// From
// src/Rendering/0x00586D20_GraphicsStructures_StreamDataXMLBuilder_ParseUsage.cpp
// FUNCTION: 0x00586D20
int GraphicsStructures::StreamDataXMLBuilder::ParseUsage(const wchar_t *name)
{
    if (_wcsicmp(name, L"POSITION") == 0)
    {
        return 0;
    }
    if (_wcsicmp(name, L"BLENDWEIGHT") == 0)
    {
        return 1;
    }
    if (_wcsicmp(name, L"BLENDINDICES") == 0)
    {
        return 2;
    }
    if (_wcsicmp(name, L"NORMAL") == 0)
    {
        return 3;
    }
    if (_wcsicmp(name, L"PSIZE") == 0)
    {
        return 4;
    }
    if (_wcsicmp(name, L"TEXCOORD") == 0)
    {
        return 5;
    }
    if (_wcsicmp(name, L"TANGENT") == 0)
    {
        return 6;
    }
    if (_wcsicmp(name, L"BINORMAL") == 0)
    {
        return 7;
    }
    if (_wcsicmp(name, L"TESSFACTOR") == 0)
    {
        return 8;
    }
    if (_wcsicmp(name, L"POSITIONT") == 0)
    {
        return 9;
    }
    if (_wcsicmp(name, L"COLOR") == 0)
    {
        return 10;
    }
    if (_wcsicmp(name, L"FOG") == 0)
    {
        return 11;
    }
    if (_wcsicmp(name, L"DEPTH") == 0)
    {
        return 12;
    }
    return _wcsicmp(name, L"SAMPLE") == 0 ? 13 : -1;
}

// From
// src/Rendering/0x00586EA0_GraphicsStructures_StreamDataXMLBuilder_ChooseCompactFormat.cpp
// FUNCTION: 0x00586EA0
void GraphicsStructures::StreamDataXMLBuilder::ChooseCompactFormat()
{
    if (keepFormat == 0)
    {
        if (HasSemantic() == 1)
        {
            if (GetDataType() == 3)
            {
                if (GetUsage() != 0 || s_fullPrecisionPositions == 0)
                {
                    SetDataType(0x10);
                }
                return;
            }
            if (GetDataType() == 1)
            {
                SetDataType(0xf);
            }
        }
        else
        {
            if (GetIndexType() == 1 && vertexCount < 0x10000)
            {
                SetIndexType(0);
            }
        }
    }
}

// From
// src/Rendering/0x00586F20_GraphicsStructures_StreamDataXMLBuilder_Finish.cpp
// FUNCTION: 0x00586F20
void GraphicsStructures::StreamDataXMLBuilder::Finish()
{
    wchar_t *text = this->text;
    if ((unsigned int)XMLNodeBuilder_data.length > 0)
    {
        text = reinterpret_cast<wchar_t *>(XMLNodeBuilder_data.buffer);
    }
    int count;
    int stride;
    if (GetElementCount() == 0 && GetIndexCount() == 0)
    {
        isEmpty = 1;
        return;
    }
    ChooseCompactFormat();
    if (GetColumnCount() == 0)
    {
        if (HasSemantic())
        {
            stride = (int)D3DDriver::GetVertexElementTypeSize(GetDataType());
            SetStride((int)stride);
            count = GetElementCount();
            SetVertexData(new unsigned char[count * stride]);
        }
        else
        {
            stride = GetIndexType() ? 4 : 2;
            count = GetIndexCount();
            SetVertexData(new unsigned char[count * stride]);
        }
    }
    if (HasSemantic())
    {
        int base = GetDataSize() + GetColumnCount();
        int n = ParseVertexElement(text, GetDataType(), reinterpret_cast<unsigned char *>(base));
        AddDataSize(n);
    }
    else
    {
        int base = GetDataSize() + GetColumnCount();
        int n = ParseIndexList(text, GetIndexType(), (void *)base);
        AddDataSize(n);
    }
}

// From
// src/Rendering/0x00587050_GraphicsStructures_StreamDataXMLBuilder_ParsePrimitiveType.cpp
// FUNCTION: 0x00587050
int GraphicsStructures::StreamDataXMLBuilder::ParsePrimitiveType(const wchar_t *name)
{
    return (_wcsicmp(name, L"TRIANGLES") != 0) ? -1 : 0;
}

// From
// src/Rendering/0x00587070_GraphicsStructures_StreamDataXMLBuilder_ParseIndexFormat.cpp
// FUNCTION: 0x00587070
int GraphicsStructures::StreamDataXMLBuilder::ParseIndexFormat(const wchar_t *name)
{
    if (_wcsicmp(name, L"Index32") == 0)
    {
        return 1;
    }
    return (_wcsicmp(name, L"Index16") != 0) ? -1 : 0;
}

// Built at startup (0x00ACFD40..0x00ACFE60).
#pragma bss_seg(push, ".bss$nt0")
static ECBase::ECString s_nameTagUhm(L"uhm_");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt1")
static ECBase::ECString s_nameTagUem(L"uem_");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt2")
static ECBase::ECString s_nameTagUlm(L"ulm_");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt3")
static ECBase::ECString s_nameTagUhmBas(L"_uhm_bas");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt4")
static ECBase::ECString s_nameTagUemBas(L"_uem_bas");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt5")
static ECBase::ECString s_nameTagUlmBas(L"_ulm_bas");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt6")
static ECBase::ECString s_nameTagHar(L"_har_");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt7")
static ECBase::ECString s_nameTagUh(L"uh_");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt8")
static ECBase::ECString s_nameTagUl(L"ul_");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$nt9")
static ECBase::ECString s_nameTagUe(L"ue_");
#pragma bss_seg(pop)

// From
// src/Rendering/0x005870B0_GraphicsStructures_StreamDataXMLBuilder_SetFullPrecisionFromMeshName.cpp
// FUNCTION: 0x005870B0
void GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionFromMeshName(void *resourceName)
{
    ECBase::ECString name = static_cast<const ECBase::ECString *>(resourceName)->ToLowerAscii();
    if (name.find(s_nameTagUhm, 0) == -1)
    {
        if (name.find(s_nameTagUem, 0) == -1)
        {
            if (name.find(s_nameTagUlm, 0) == -1)
            {
                if (name.find(s_nameTagUhmBas, 0) == -1)
                {
                    if (name.find(s_nameTagUemBas, 0) == -1)
                    {
                        if (name.find(s_nameTagUlmBas, 0) == -1)
                        {
                            if (name.find(s_nameTagHar, 0) == -1)
                            {
                                if (name.find(s_nameTagUh, 0) == -1)
                                {
                                    if (name.find(s_nameTagUl, 0) == -1)
                                    {
                                        if (name.find(s_nameTagUe, 0) == -1)
                                        {
                                            s_fullPrecisionPositions = 0;
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    s_fullPrecisionPositions = 1;
}

// From
// src/Rendering/0x00587210_GraphicsStructures_StreamDataXMLBuilder_SetFullPrecisionPositions.cpp
// FUNCTION: 0x00587210
void GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionPositions(bool enabled)
{
    s_fullPrecisionPositions = enabled;
}

// From
// src/Rendering/0x00587220_GraphicsStructures_StreamDataXMLBuilder_ClearFullPrecisionPositions.cpp
// FUNCTION: 0x00587220
void GraphicsStructures::StreamDataXMLBuilder::ClearFullPrecisionPositions()
{
    s_fullPrecisionPositions = false;
}

// From
// src/Rendering/0x00587230_GraphicsStructures_StreamDataXMLBuilder_SetIsIndexData.cpp
// FUNCTION: 0x00587230
void GraphicsStructures::StreamDataXMLBuilder::SetIsIndexData()
{
    isIndexData = true;
}

// From
// src/Rendering/0x00587240_GraphicsStructures_StreamDataXMLBuilder_SetHasSemantic.cpp
// FUNCTION: 0x00587240
void GraphicsStructures::StreamDataXMLBuilder::SetHasSemantic()
{
    hasSemantic = true;
}

// From
// src/Rendering/0x00587250_GraphicsStructures_StreamDataXMLBuilder_SetIndexType.cpp
// FUNCTION: 0x00587250
void GraphicsStructures::StreamDataXMLBuilder::SetIndexType(int indexType)
{
    this->indexType = indexType;
}

// From
// src/Rendering/0x00587260_GraphicsStructures_StreamDataXMLBuilder_SetPrimitiveType.cpp
// FUNCTION: 0x00587260
void GraphicsStructures::StreamDataXMLBuilder::SetPrimitiveType(int primitiveType)
{
    this->primitiveType = primitiveType;
}

// From
// src/Rendering/0x00587270_GraphicsStructures_StreamDataXMLBuilder_SetLooping.cpp
// FUNCTION: 0x00587270
void GraphicsStructures::StreamDataXMLBuilder::SetLooping()
{
    isLooping = true;
}

// From
// src/Rendering/0x00587280_GraphicsStructures_StreamDataXMLBuilder_SetInstanced.cpp
// FUNCTION: 0x00587280
void GraphicsStructures::StreamDataXMLBuilder::SetInstanced()
{
    isInstanced = true;
}

// From
// src/Rendering/0x00587290_GraphicsStructures_StreamDataXMLBuilder_StreamDataXMLBuilder.cpp
// FUNCTION: 0x00587290
GraphicsStructures::StreamDataXMLBuilder::StreamDataXMLBuilder()
{
    usage = -1;
    indexType = -1;
    isIndexData = 0;
    hasSemantic = 0;
    elementCount = 0;
    vertexData = 0;
    indexCount = 0;
    primitiveType = 0;
    dataSize = 0;
    text = 0;
    textLength = 0;
    textCapacity = 0;
    isLooping = 0;
    frequency = 1;
    isInstanced = 0;
    isEmpty = 0;
    vertexCount = 0;
    keepFormat = 0;
}

// From
// src/Rendering/0x00587350_GraphicsStructures_StreamDataXMLBuilder_HasSemantic.cpp
// FUNCTION: 0x00587350
bool GraphicsStructures::StreamDataXMLBuilder::HasSemantic()
{
    return hasSemantic;
}

// From
// src/Rendering/0x00587360_GraphicsStructures_StreamDataXMLBuilder_TakeVertexData.cpp
// FUNCTION: 0x00587360
void *GraphicsStructures::StreamDataXMLBuilder::TakeVertexData()
{
    void *v = vertexData;
    vertexData = 0;
    return v;
}

// From
// src/Rendering/0x00587370_GraphicsStructures_StreamDataXMLBuilder_AddDataSize.cpp
// FUNCTION: 0x00587370
void GraphicsStructures::StreamDataXMLBuilder::AddDataSize(int bytes)
{
    dataSize += bytes;
}

// From
// src/Rendering/0x00587380_GraphicsStructures_StreamDataXMLBuilder_IsLooping.cpp
// FUNCTION: 0x00587380
bool GraphicsStructures::StreamDataXMLBuilder::IsLooping()
{
    return isLooping;
}

// From
// src/Rendering/0x00587390_GraphicsStructures_StreamDataXMLBuilder_GetFrequency.cpp
// FUNCTION: 0x00587390
int GraphicsStructures::StreamDataXMLBuilder::GetFrequency()
{
    return frequency;
}

// From
// src/Rendering/0x005873A0_GraphicsStructures_StreamDataXMLBuilder_IsInstanced.cpp
// FUNCTION: 0x005873A0
bool GraphicsStructures::StreamDataXMLBuilder::IsInstanced()
{
    return isInstanced;
}

// From
// src/Rendering/0x005873B0_GraphicsStructures_StreamDataXMLBuilder_SetDword_0x5C.cpp
// FUNCTION: 0x005873B0
void GraphicsStructures::StreamDataXMLBuilder::SetDword_0x5C(int value)
{
    vertexCount = value;
}

// From
// src/Rendering/0x005873C0_GraphicsStructures_StreamDataXMLBuilder_StreamDataXMLBuilder.cpp
// FUNCTION: 0x005873C0
GraphicsStructures::StreamDataXMLBuilder::~StreamDataXMLBuilder()
{
    ::operator delete(vertexData);
    ::operator delete(text);
}

// From
// src/Rendering/0x00587440_GraphicsStructures_StreamDataXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x00587440
void GraphicsStructures::StreamDataXMLBuilder::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[i] == 0)
        return;
    const wchar_t **cur;
    do
    {
        cur = attributes + i;
        if (_wcsicmp(cur[0], L"Semantic") == 0)
        {
            if (_wcsicmp(cur[1], L"Indices") == 0)
            {
                SetIsIndexData();
            }
            else
            {
                int usage = ParseUsage(cur[1]);
                SetHasSemantic();
                SetUsage(usage);
            }
        }
        else if (_wcsicmp(cur[0], L"Type") == 0)
        {
            int v = ParseDataType(cur[1]);
            SetDataType(v);
        }
        else if (_wcsicmp(cur[0], L"ElementCount") == 0)
        {
            int v = _wtoi(cur[1]);
            SetElementCount(v);
        }
        else if (_wcsicmp(cur[0], L"IndexCount") == 0)
        {
            int v = _wtoi(cur[1]);
            SetIndexCount(v);
        }
        else if (_wcsicmp(cur[0], L"IndexType") == 0)
        {
            int v = ParseIndexFormat(cur[1]);
            SetIndexType(v);
        }
        else if (_wcsicmp(cur[0], L"PrimitiveType") == 0)
        {
            int v = ParsePrimitiveType(cur[1]);
            SetPrimitiveType(v);
        }
        else if (_wcsicmp(cur[0], L"Looping") == 0)
        {
            SetLooping();
        }
        else if (_wcsicmp(cur[0], L"Instance") == 0)
        {
            SetInstanced();
        }
        else if (_wcsicmp(cur[0], L"Frequency") == 0)
        {
            int v = _wtoi(cur[1]);
            SetFrequency(v);
        }
        i += 2;
    } while (attributes[i] != 0);
}

// From
// src/Rendering/0x00587630_GraphicsStructures_StreamDataXMLBuilder_StreamDataXMLBuilder.cpp
// FUNCTION: 0x00587630
GraphicsStructures::StreamDataXMLBuilder::StreamDataXMLBuilder(void *attributeMap)
    : XMLBuilder(InitializeXMLBuilder(this))
{
    StreamAttrMap &attrs = *static_cast<StreamAttrMap *>(attributeMap);
    isIndexData = 0;
    hasSemantic = 0;
    usage = -1;
    elementCount = 0;
    vertexData = 0;
    indexCount = 0;
    indexType = -1;
    primitiveType = 0;
    dataSize = 0;
    text = 0;
    textLength = 0;
    textCapacity = 0;
    isLooping = 0;
    frequency = 1;
    isInstanced = 0;
    isEmpty = 0;
    vertexCount = 0;
    keepFormat = 0;
    ECBase::ECString frequency;
    if (StreamStringEqualWide(attrs[L"Semantic"], L"Indices"))
        isIndexData = 1;
    else if (StreamStringNotEqualWide(attrs[L"Semantic"], L""))
    {
        hasSemantic = 1;
        int usage = ParseUsage(attrs[L"Semantic"].c_str());
        this->usage = usage;
    }
    if (attrs[L"Type"] != "")
        dataType = ParseDataType(attrs[L"Type"].c_str());
    if (attrs[L"Looping"] != "")
        isLooping = 1;
    if (attrs[L"Instance"] != "")
        isInstanced = 1;
    elementCount = attrs[L"ElementCount"].WideToLongSigned();
    primitiveType = ParsePrimitiveType(attrs[L"PrimitiveType"].c_str());
    indexCount = attrs[L"IndexCount"].WideToLongSigned();
    indexType = ParseIndexFormat(attrs[L"IndexType"].c_str());
    if (StreamAttrContains(attrs, L"Frequency") && !(frequency = attrs[L"Frequency"]).empty())
        this->frequency = frequency.WideToLongSigned();
}

// FUNCTION: 0x00747B70
void GraphicsStructures::StreamDataXMLBuilder::SetDataType(int value)
{
    dataType = value;
}

// FUNCTION: 0x00747B90
void GraphicsStructures::StreamDataXMLBuilder::SetIndexCount(int value)
{
    indexCount = value;
}

// FUNCTION: 0x0086A210
int GraphicsStructures::StreamDataXMLBuilder::GetUsage()
{
    return usage;
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
int GraphicsStructures::StreamDataXMLBuilder::GetDataSize()
{
    return dataSize;
}

// folded in the exe with Stub::SetDword_0x28 (0x0054F750)
void GraphicsStructures::StreamDataXMLBuilder::SetStride(int value)
{
    stride = value;
}

// folded in the exe with Stub::GetDword_0x28 (0x0055CBD0)
int GraphicsStructures::StreamDataXMLBuilder::GetStride()
{
    return stride;
}

// folded in the exe with Stub::SetDword_0x24 (0x0057F620)
void GraphicsStructures::StreamDataXMLBuilder::SetElementCount(int value)
{
    elementCount = value;
}

// folded in the exe with Stub::GetDword_0x38 (0x00870300)
int GraphicsStructures::StreamDataXMLBuilder::GetPrimitiveType()
{
    return primitiveType;
}

// folded in the exe with Stub::GetDword_0x5C (0x00874E40)
int GraphicsStructures::StreamDataXMLBuilder::GetVertexCount()
{
    return vertexCount;
}

// folded in the exe with Stub::GetDword_0x20 (0x009601A0)
int GraphicsStructures::StreamDataXMLBuilder::GetDataType()
{
    return dataType;
}

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
int GraphicsStructures::StreamDataXMLBuilder::GetIndexType()
{
    return indexType;
}

// folded in the exe with Graphics::MaterialSemantic::GetTechnique (0x004F6A80)
int GraphicsStructures::StreamDataXMLBuilder::GetElementCount()
{
    return elementCount;
}

// folded in the exe with GEvent::IsSignaled (0x00507270)
bool GraphicsStructures::StreamDataXMLBuilder::IsSignaled()
{
    return isIndexData;
}

// folded in the exe with 0x004431A0
int GraphicsStructures::StreamDataXMLBuilder::GetIndexCount()
{
    return indexCount;
}

// folded in the exe with G2DA::GetColumnCount (0x004ECF70)
unsigned int GraphicsStructures::StreamDataXMLBuilder::GetColumnCount()
{
    return reinterpret_cast<unsigned int>(vertexData);
}
