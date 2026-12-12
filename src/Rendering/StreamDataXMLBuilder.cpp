#include "PCH/GraphicsPCH.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "dao_x87.h"
#include <stdlib.h>
#include <wchar.h>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "Gff4/FlatFile.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "Online/NameValueMap.h"

typedef Online::NameValueMap StreamAttrMap;

namespace D3DDriver
{
unsigned int __cdecl VertexElementSizeOf(int type);
}

bool GraphicsStructures::StreamDataXMLBuilder::s_fullPrecisionPositions;

namespace ECBase
{
static inline bool operator!=(ECString &a, const ECString &b)
{
    return a != &b;
}
} // namespace ECBase

static inline bool StreamStringEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator==(b);
}

static inline bool StreamStringNotEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator!=(b);
}

static inline bool StreamAttrFound(StreamAttrMap &m, const ECBase::ECString &k)
{
    StreamAttrMap::iterator e = m.end();
    StreamAttrMap::iterator i = m.lower_bound(k);
    return i != e;
}

static inline bool StreamAttrContains(StreamAttrMap &m, const ECBase::ECString &k)
{
    return !m.empty() && StreamAttrFound(m, k);
}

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
GraphicsStructures::DeclUsage GraphicsStructures::StreamDataXMLBuilder::ParseUsage(const wchar_t *name)
{
    if (_wcsicmp(name, L"POSITION") == 0)
    {
        return DECLUSAGE_POSITION;
    }
    if (_wcsicmp(name, L"BLENDWEIGHT") == 0)
    {
        return DECLUSAGE_BLENDWEIGHT;
    }
    if (_wcsicmp(name, L"BLENDINDICES") == 0)
    {
        return DECLUSAGE_BLENDINDICES;
    }
    if (_wcsicmp(name, L"NORMAL") == 0)
    {
        return DECLUSAGE_NORMAL;
    }
    if (_wcsicmp(name, L"PSIZE") == 0)
    {
        return DECLUSAGE_PSIZE;
    }
    if (_wcsicmp(name, L"TEXCOORD") == 0)
    {
        return DECLUSAGE_TEXCOORD;
    }
    if (_wcsicmp(name, L"TANGENT") == 0)
    {
        return DECLUSAGE_TANGENT;
    }
    if (_wcsicmp(name, L"BINORMAL") == 0)
    {
        return DECLUSAGE_BINORMAL;
    }
    if (_wcsicmp(name, L"TESSFACTOR") == 0)
    {
        return DECLUSAGE_TESSFACTOR;
    }
    if (_wcsicmp(name, L"POSITIONT") == 0)
    {
        return DECLUSAGE_POSITIONT;
    }
    if (_wcsicmp(name, L"COLOR") == 0)
    {
        return DECLUSAGE_COLOR;
    }
    if (_wcsicmp(name, L"FOG") == 0)
    {
        return DECLUSAGE_FOG;
    }
    if (_wcsicmp(name, L"DEPTH") == 0)
    {
        return DECLUSAGE_DEPTH;
    }
    return _wcsicmp(name, L"SAMPLE") == 0 ? DECLUSAGE_SAMPLE : DECLUSAGE_INVALID;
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
                if (GetUsage() != DECLUSAGE_POSITION || s_fullPrecisionPositions == 0)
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
        text = XMLNodeBuilder_data.buffer;
    }
    int count;
    int stride;
    if (GetElementCount() == 0 && GetIndexCount() == 0)
    {
        isEmpty = 1;
        return;
    }
    ChooseCompactFormat();
    if (GetVertexData() == 0)
    {
        if (HasSemantic())
        {
            stride = D3DDriver::VertexElementSizeOf(GetDataType());
            SetStride(stride);
            count = GetElementCount();
            SetVertexData(new char[count * stride]);
        }
        else
        {
            stride = GetIndexType() ? 4 : 2;
            count = GetIndexCount();
            SetVertexData(new char[count * stride]);
        }
    }
    if (HasSemantic())
    {
        char *base = GetDataSize() + GetVertexData();
        int n = ParseVertexElement(text, GetDataType(), base);
        AddDataSize(n);
    }
    else
    {
        char *base = GetDataSize() + GetVertexData();
        int n = ParseIndexList(text, GetIndexType(), base);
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

// Built at startup (0x00ACFD40..0x00ACFE60; atexit destructors 0x00AD6140..0x00AD61D0).
static ECBase::ECString s_nameTagUhm(L"uhm_");
static ECBase::ECString s_nameTagUem(L"uem_");
static ECBase::ECString s_nameTagUlm(L"ulm_");
static ECBase::ECString s_nameTagUhmBas(L"_uhm_bas");
static ECBase::ECString s_nameTagUemBas(L"_uem_bas");
static ECBase::ECString s_nameTagUlmBas(L"_ulm_bas");
static ECBase::ECString s_nameTagHar(L"_har_");
static ECBase::ECString s_nameTagUh(L"uh_");
static ECBase::ECString s_nameTagUl(L"ul_");
static ECBase::ECString s_nameTagUe(L"ue_");

// FUNCTION: 0x00ACFD40 `dynamic initializer for 's_nameTagUhm''
// FUNCTION: 0x00AD6140 `dynamic atexit destructor for 's_nameTagUhm''
// FUNCTION: 0x00ACFD60 `dynamic initializer for 's_nameTagUem''
// FUNCTION: 0x00AD6150 `dynamic atexit destructor for 's_nameTagUem''
// FUNCTION: 0x00ACFD80 `dynamic initializer for 's_nameTagUlm''
// FUNCTION: 0x00AD6160 `dynamic atexit destructor for 's_nameTagUlm''
// FUNCTION: 0x00ACFDA0 `dynamic initializer for 's_nameTagUhmBas''
// FUNCTION: 0x00AD6170 `dynamic atexit destructor for 's_nameTagUhmBas''
// FUNCTION: 0x00ACFDC0 `dynamic initializer for 's_nameTagUemBas''
// FUNCTION: 0x00AD6180 `dynamic atexit destructor for 's_nameTagUemBas''
// FUNCTION: 0x00ACFDE0 `dynamic initializer for 's_nameTagUlmBas''
// FUNCTION: 0x00AD6190 `dynamic atexit destructor for 's_nameTagUlmBas''
// FUNCTION: 0x00ACFE00 `dynamic initializer for 's_nameTagHar''
// FUNCTION: 0x00AD61A0 `dynamic atexit destructor for 's_nameTagHar''
// FUNCTION: 0x00ACFE20 `dynamic initializer for 's_nameTagUh''
// FUNCTION: 0x00AD61B0 `dynamic atexit destructor for 's_nameTagUh''
// FUNCTION: 0x00ACFE40 `dynamic initializer for 's_nameTagUl''
// FUNCTION: 0x00AD61C0 `dynamic atexit destructor for 's_nameTagUl''
// FUNCTION: 0x00ACFE60 `dynamic initializer for 's_nameTagUe''
// FUNCTION: 0x00AD61D0 `dynamic atexit destructor for 's_nameTagUe''

// From
// src/Rendering/0x005870B0_GraphicsStructures_StreamDataXMLBuilder_SetFullPrecisionFromMeshName.cpp
// FUNCTION: 0x005870B0
void GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionFromMeshName(ECBase::ECString *resourceName)
{
    ECBase::ECString name = resourceName->ToLowerAscii();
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
    usage = DECLUSAGE_INVALID;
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
char *GraphicsStructures::StreamDataXMLBuilder::TakeVertexData()
{
    char *v = vertexData;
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

// FUNCTION: 0x005873B0
void GraphicsStructures::StreamDataXMLBuilder::SetVertexCount(int value)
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
                DeclUsage usage = ParseUsage(cur[1]);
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
GraphicsStructures::StreamDataXMLBuilder::StreamDataXMLBuilder(Online::NameValueMap *attributeMap)
{
    StreamAttrMap &attrs = *attributeMap;
    isIndexData = 0;
    hasSemantic = 0;
    usage = DECLUSAGE_INVALID;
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
        DeclUsage usage = ParseUsage(attrs[L"Semantic"].c_str());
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

// Folded with CAppearance::SetBodyTint and CAppearance::SetEyesColor.
void GraphicsStructures::StreamDataXMLBuilder::SetDataType(int value)
{
    dataType = value;
}

void GraphicsStructures::StreamDataXMLBuilder::SetIndexCount(int value)
{
    indexCount = value;
}

// folded in the exe with Stub::GetDword_0x28 (0x0055CBD0)
int GraphicsStructures::StreamDataXMLBuilder::GetStride()
{
    return stride;
}

// folded in the exe with Stub::GetDword_0x38 (0x00870300)
int GraphicsStructures::StreamDataXMLBuilder::GetPrimitiveType()
{
    return primitiveType;
}

// folded in the exe with GEvent::IsSignaled (0x00507270)
bool GraphicsStructures::StreamDataXMLBuilder::IsIndexData()
{
    return isIndexData;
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

// folded in the exe with Stub::SetDword_0x24 (0x0057F620)
void GraphicsStructures::StreamDataXMLBuilder::SetElementCount(int value)
{
    elementCount = value;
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

// folded in the exe with 0x004431A0
int GraphicsStructures::StreamDataXMLBuilder::GetIndexCount()
{
    return indexCount;
}

// folded in the exe with G2DA::GetColumnCount (0x004ECF70)
char *GraphicsStructures::StreamDataXMLBuilder::GetVertexData()
{
    return vertexData;
}

// folded in the exe with D3DDriver::D3DIndexStream::GetSizeInBytes (0x0086A210)
inline GraphicsStructures::DeclUsage GraphicsStructures::StreamDataXMLBuilder::GetUsage()
{
    return usage;
}

// folded in the exe with Stub::GetDword_0x5C (0x00874E40)
inline int GraphicsStructures::StreamDataXMLBuilder::GetVertexCount()
{
    return vertexCount;
}
