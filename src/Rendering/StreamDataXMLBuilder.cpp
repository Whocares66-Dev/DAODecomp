#include <stdlib.h>
#include <wchar.h>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"

typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > StreamAttrMap;
template<> ECBase::ECString& StreamAttrMap::operator[](const ECBase::ECString&);
template<> StreamAttrMap::iterator StreamAttrMap::_Mybase::lower_bound(const ECBase::ECString&);

namespace GraphicsStructures {
int __cdecl ParseVertexElement(unsigned char* out, int declType, const wchar_t* text);
int __cdecl ParseIndexList(const wchar_t* text, int indexType, void* out);
}

namespace D3DDriver {
unsigned int __cdecl GetVertexElementTypeSize(int type);
}

bool GraphicsStructures::StreamDataXMLBuilder::s_fullPrecisionPositions;

namespace ECBase {
static __forceinline bool operator!=(ECString& a, const ECString& b) {
    return a.operator!=(const_cast<ECString*>(&b));
}
}

static __forceinline bool StreamStringEqualWide(ECBase::ECString& a, const wchar_t* b) {
    return a.operator==(b);
}

static __forceinline bool StreamStringNotEqualWide(ECBase::ECString& a, const wchar_t* b) {
    return a.operator!=(b);
}

static __forceinline bool StreamAttrFound(StreamAttrMap& m, const ECBase::ECString& k) {
    StreamAttrMap::iterator e = m.end();
    StreamAttrMap::iterator i = m.lower_bound(k);
    return i != e;
}

static __forceinline bool StreamAttrContains(StreamAttrMap& m, const ECBase::ECString& k) {
    return !m.empty() && StreamAttrFound(m, k);
}

namespace GraphicsStructures {
__forceinline const XMLBuilder& InitializeXMLBuilder(XMLBuilder* builder) { builder->unk4=4; return *builder; }
}

// From src/Rendering/0x00586B20_GraphicsStructures_StreamDataXMLBuilder_EndElement.cpp
// FUNCTION: 0x00586B20
void GraphicsStructures::StreamDataXMLBuilder::EndElement(const wchar_t* name)
{
    if (_wcsicmp(name, L"Data") == 0) {
        Finish();
    }
}

// From src/Rendering/0x00586B50_GraphicsStructures_StreamDataXMLBuilder_ParseDataType.cpp
// FUNCTION: 0x00586B50
int GraphicsStructures::StreamDataXMLBuilder::ParseDataType(const wchar_t* name)
{
    if (_wcsicmp(name, L"FLOAT1") == 0) {
        return 0;
    }
    if (_wcsicmp(name, L"FLOAT2") == 0) {
        return 1;
    }
    if (_wcsicmp(name, L"FLOAT3") == 0) {
        return 2;
    }
    if (_wcsicmp(name, L"FLOAT4") == 0) {
        return 3;
    }
    if (_wcsicmp(name, L"COLOR") == 0) {
        return 4;
    }
    if (_wcsicmp(name, L"UBYTE4") == 0) {
        return 5;
    }
    if (_wcsicmp(name, L"SHORT2") == 0) {
        return 6;
    }
    if (_wcsicmp(name, L"SHORT4") == 0) {
        return 7;
    }
    if (_wcsicmp(name, L"UBYTE4N") == 0) {
        return 8;
    }
    if (_wcsicmp(name, L"SHORT2N") == 0) {
        return 9;
    }
    if (_wcsicmp(name, L"SHORT4N") == 0) {
        return 10;
    }
    if (_wcsicmp(name, L"USHORT2N") == 0) {
        return 11;
    }
    if (_wcsicmp(name, L"USHORT4N") == 0) {
        return 12;
    }
    if (_wcsicmp(name, L"UDEC3") == 0) {
        return 13;
    }
    if (_wcsicmp(name, L"DEC3N") == 0) {
        return 14;
    }
    if (_wcsicmp(name, L"FLOAT16_2") == 0) {
        return 15;
    }
    return _wcsicmp(name, L"FLOAT16_4") == 0 ? 16 : -1;
}

// From src/Rendering/0x00586D20_GraphicsStructures_StreamDataXMLBuilder_ParseUsage.cpp
// FUNCTION: 0x00586D20
int GraphicsStructures::StreamDataXMLBuilder::ParseUsage(const wchar_t* name)
{
    if (_wcsicmp(name, L"POSITION") == 0) {
        return 0;
    }
    if (_wcsicmp(name, L"BLENDWEIGHT") == 0) {
        return 1;
    }
    if (_wcsicmp(name, L"BLENDINDICES") == 0) {
        return 2;
    }
    if (_wcsicmp(name, L"NORMAL") == 0) {
        return 3;
    }
    if (_wcsicmp(name, L"PSIZE") == 0) {
        return 4;
    }
    if (_wcsicmp(name, L"TEXCOORD") == 0) {
        return 5;
    }
    if (_wcsicmp(name, L"TANGENT") == 0) {
        return 6;
    }
    if (_wcsicmp(name, L"BINORMAL") == 0) {
        return 7;
    }
    if (_wcsicmp(name, L"TESSFACTOR") == 0) {
        return 8;
    }
    if (_wcsicmp(name, L"POSITIONT") == 0) {
        return 9;
    }
    if (_wcsicmp(name, L"COLOR") == 0) {
        return 10;
    }
    if (_wcsicmp(name, L"FOG") == 0) {
        return 11;
    }
    if (_wcsicmp(name, L"DEPTH") == 0) {
        return 12;
    }
    return _wcsicmp(name, L"SAMPLE") == 0 ? 13 : -1;
}

// From src/Rendering/0x00586EA0_GraphicsStructures_StreamDataXMLBuilder_ChooseCompactFormat.cpp
// FUNCTION: 0x00586EA0
void GraphicsStructures::StreamDataXMLBuilder::ChooseCompactFormat()
{
    if (unk60 == 0) {
        if (HasSemantic() == 1) {
            if (vf20() == 3) {
                if (vf64() != 0 || s_fullPrecisionPositions == 0) {
                    vf1C(0x10);
                }
                return;
            }
            if (vf20() == 1) {
                vf1C(0xf);
            }
        } else {
            if (vf48() == 1 && unk5C < 0x10000) {
                SetIndexType(0);
            }
        }
    }
}

// From src/Rendering/0x00586F20_GraphicsStructures_StreamDataXMLBuilder_Finish.cpp
// FUNCTION: 0x00586F20
void GraphicsStructures::StreamDataXMLBuilder::Finish()
{
    wchar_t* text = unk40;
    if ((unsigned int)XMLNodeBuilder_data.unk4 > 0) {
        text = reinterpret_cast<wchar_t*>(XMLNodeBuilder_data.unk8);
    }
    int count;
    int stride;
    if (vf30() == 0 && vf3C() == 0) {
        unk59 = 1;
        return;
    }
    ChooseCompactFormat();
    if (GetColumnCount() == 0) {
        if (HasSemantic()) {
            stride = (int)D3DDriver::GetVertexElementTypeSize(vf20());
            vf34((int)stride);
            count = vf30();
            vf28(new unsigned char[count * stride]);
        } else {
            stride = vf48() ? 4 : 2;
            count = vf3C();
            vf28(new unsigned char[count * stride]);
        }
    }
    if (HasSemantic()) {
        int base = vf5C() + GetColumnCount();
        int n = ParseVertexElement((unsigned char*)text, vf20(), (wchar_t*)base);
        AddDataSize(n);
    } else {
        int base = vf5C() + GetColumnCount();
        int n = ParseIndexList(text, vf48(), (void*)base);
        AddDataSize(n);
    }
}

// From src/Rendering/0x00587050_GraphicsStructures_StreamDataXMLBuilder_ParsePrimitiveType.cpp
// FUNCTION: 0x00587050
int GraphicsStructures::StreamDataXMLBuilder::ParsePrimitiveType(const wchar_t* name)
{
    return (_wcsicmp(name, L"TRIANGLES") != 0) ? -1 : 0;
}

// From src/Rendering/0x00587070_GraphicsStructures_StreamDataXMLBuilder_ParseIndexFormat.cpp
// FUNCTION: 0x00587070
int GraphicsStructures::StreamDataXMLBuilder::ParseIndexFormat(const wchar_t* name)
{
    if (_wcsicmp(name, L"Index32") == 0) {
        return 1;
    }
    return (_wcsicmp(name, L"Index16") != 0) ? -1 : 0;
}

// From src/Rendering/0x005870B0_GraphicsStructures_StreamDataXMLBuilder_SetFullPrecisionFromMeshName.cpp
// FUNCTION: 0x005870B0
void GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionFromMeshName(void* resourceName)
{
    static const char s_nameTagUhm[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagUem[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagUlm[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagUhmBas[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagUemBas[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagUlmBas[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagHar[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagUh[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagUl[sizeof(ECBase::ECString)] = {};
    static const char s_nameTagUe[sizeof(ECBase::ECString)] = {};
    ECBase::ECString name = static_cast<const ECBase::ECString*>(resourceName)->ToLowerAscii();
    if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUhm), 0) == -1) {
        if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUem), 0) == -1) {
            if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUlm), 0) == -1) {
                if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUhmBas), 0) == -1) {
                    if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUemBas), 0) == -1) {
                        if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUlmBas), 0) == -1) {
                            if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagHar), 0) == -1) {
                                if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUh), 0) == -1) {
                                    if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUl), 0) == -1) {
                                        if (name.find(*reinterpret_cast<const ECBase::ECString*>(s_nameTagUe), 0) == -1) {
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

// From src/Rendering/0x00587210_GraphicsStructures_StreamDataXMLBuilder_SetFullPrecisionPositions.cpp
// FUNCTION: 0x00587210
void GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionPositions(bool enabled)
{
    s_fullPrecisionPositions = enabled;
}

// From src/Rendering/0x00587220_GraphicsStructures_StreamDataXMLBuilder_ClearFullPrecisionPositions.cpp
// FUNCTION: 0x00587220
void GraphicsStructures::StreamDataXMLBuilder::ClearFullPrecisionPositions()
{
    s_fullPrecisionPositions = false;
}

// From src/Rendering/0x00587230_GraphicsStructures_StreamDataXMLBuilder_SetIsIndexData.cpp
// FUNCTION: 0x00587230
void GraphicsStructures::StreamDataXMLBuilder::SetIsIndexData()
{
    unk18 = true;
}

// From src/Rendering/0x00587240_GraphicsStructures_StreamDataXMLBuilder_SetHasSemantic.cpp
// FUNCTION: 0x00587240
void GraphicsStructures::StreamDataXMLBuilder::SetHasSemantic()
{
    unk19 = true;
}

// From src/Rendering/0x00587250_GraphicsStructures_StreamDataXMLBuilder_SetIndexType.cpp
// FUNCTION: 0x00587250
void GraphicsStructures::StreamDataXMLBuilder::SetIndexType(int indexType)
{
    unk34 = indexType;
}

// From src/Rendering/0x00587260_GraphicsStructures_StreamDataXMLBuilder_SetPrimitiveType.cpp
// FUNCTION: 0x00587260
void GraphicsStructures::StreamDataXMLBuilder::SetPrimitiveType(int primitiveType)
{
    this->primitiveType = primitiveType;
}

// From src/Rendering/0x00587270_GraphicsStructures_StreamDataXMLBuilder_SetLooping.cpp
// FUNCTION: 0x00587270
void GraphicsStructures::StreamDataXMLBuilder::SetLooping()
{
    unk50 = true;
}

// From src/Rendering/0x00587280_GraphicsStructures_StreamDataXMLBuilder_SetInstanced.cpp
// FUNCTION: 0x00587280
void GraphicsStructures::StreamDataXMLBuilder::SetInstanced()
{
    unk58 = true;
}

// From src/Rendering/0x00587290_GraphicsStructures_StreamDataXMLBuilder_StreamDataXMLBuilder.cpp
// FUNCTION: 0x00587290
GraphicsStructures::StreamDataXMLBuilder::StreamDataXMLBuilder()
{
    unk1C = -1;
    unk34 = -1;
    unk18 = 0;
    unk19 = 0;
    unk24 = 0;
    unk2C = 0;
    unk30 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk50 = 0;
    unk54 = 1;
    unk58 = 0;
    unk59 = 0;
    unk5C = 0;
    unk60 = 0;
}

// From src/Rendering/0x00587350_GraphicsStructures_StreamDataXMLBuilder_HasSemantic.cpp
// FUNCTION: 0x00587350
bool GraphicsStructures::StreamDataXMLBuilder::HasSemantic()
{
    return unk19;
}

// From src/Rendering/0x00587360_GraphicsStructures_StreamDataXMLBuilder_TakeVertexData.cpp
// FUNCTION: 0x00587360
void* GraphicsStructures::StreamDataXMLBuilder::TakeVertexData()
{
    void* v = unk2C;
    unk2C = 0;
    return v;
}

// From src/Rendering/0x00587370_GraphicsStructures_StreamDataXMLBuilder_AddDataSize.cpp
// FUNCTION: 0x00587370
void GraphicsStructures::StreamDataXMLBuilder::AddDataSize(int bytes)
{
    dataSize += bytes;
}

// From src/Rendering/0x00587380_GraphicsStructures_StreamDataXMLBuilder_IsLooping.cpp
// FUNCTION: 0x00587380
bool GraphicsStructures::StreamDataXMLBuilder::IsLooping()
{
    return unk50;
}

// From src/Rendering/0x00587390_GraphicsStructures_StreamDataXMLBuilder_GetFrequency.cpp
// FUNCTION: 0x00587390
int GraphicsStructures::StreamDataXMLBuilder::GetFrequency()
{
    return unk54;
}

// From src/Rendering/0x005873A0_GraphicsStructures_StreamDataXMLBuilder_IsInstanced.cpp
// FUNCTION: 0x005873A0
bool GraphicsStructures::StreamDataXMLBuilder::IsInstanced()
{
    return unk58;
}

// From src/Rendering/0x005873B0_GraphicsStructures_StreamDataXMLBuilder_SetDword_0x5C.cpp
// FUNCTION: 0x005873B0
void GraphicsStructures::StreamDataXMLBuilder::SetDword_0x5C(int value)
{
    unk5C = value;
}

// From src/Rendering/0x005873C0_GraphicsStructures_StreamDataXMLBuilder_StreamDataXMLBuilder.cpp
// FUNCTION: 0x005873C0
GraphicsStructures::StreamDataXMLBuilder::~StreamDataXMLBuilder()
{
    ::operator delete(unk2C);
    ::operator delete(unk40);
}

// From src/Rendering/0x00587440_GraphicsStructures_StreamDataXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x00587440
void GraphicsStructures::StreamDataXMLBuilder::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[i] == 0)
        return;
    const wchar_t **cur;
    do {
        cur = attributes + i;
        if (_wcsicmp(cur[0], L"Semantic") == 0) {
            if (_wcsicmp(cur[1], L"Indices") == 0) {
                SetIsIndexData();
            } else {
                int usage = ParseUsage(cur[1]);
                SetHasSemantic();
                vf14(usage);
            }
        } else if (_wcsicmp(cur[0], L"Type") == 0) {
            int v = ParseDataType(cur[1]);
            vf1C(v);
        } else if (_wcsicmp(cur[0], L"ElementCount") == 0) {
            int v = _wtoi(cur[1]);
            vf2C(v);
        } else if (_wcsicmp(cur[0], L"IndexCount") == 0) {
            int v = _wtoi(cur[1]);
            vf40(v);
        } else if (_wcsicmp(cur[0], L"IndexType") == 0) {
            int v = ParseIndexFormat(cur[1]);
            SetIndexType(v);
        } else if (_wcsicmp(cur[0], L"PrimitiveType") == 0) {
            int v = ParsePrimitiveType(cur[1]);
            SetPrimitiveType(v);
        } else if (_wcsicmp(cur[0], L"Looping") == 0) {
            SetLooping();
        } else if (_wcsicmp(cur[0], L"Instance") == 0) {
            SetInstanced();
        } else if (_wcsicmp(cur[0], L"Frequency") == 0) {
            int v = _wtoi(cur[1]);
            vf70(v);
        }
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x00587630_GraphicsStructures_StreamDataXMLBuilder_StreamDataXMLBuilder.cpp
// FUNCTION: 0x00587630
GraphicsStructures::StreamDataXMLBuilder::StreamDataXMLBuilder(void* attributeMap)
 : XMLBuilder(InitializeXMLBuilder(this))
{
 StreamAttrMap& attrs = *static_cast<StreamAttrMap*>(attributeMap);
 unk18=0; unk19=0; unk1C=-1; unk24=0; unk2C=0; unk30=0; unk34=-1; unk38=0; unk3C=0; unk40=0; unk44=0; unk48=0; unk50=0; unk54=1; unk58=0; unk59=0; unk5C=0; unk60=0;
 ECBase::ECString frequency;
 if (StreamStringEqualWide(attrs[L"Semantic"], L"Indices")) unk18=1;
 else if (StreamStringNotEqualWide(attrs[L"Semantic"], L"")) { unk19=1; int usage=ParseUsage(attrs[L"Semantic"].c_str()); unk1C=usage; }
 if (attrs[L"Type"] != "") unk20=ParseDataType(attrs[L"Type"].c_str());
 if (attrs[L"Looping"] != "") unk50=1;
 if (attrs[L"Instance"] != "") unk58=1;
 unk24=attrs[L"ElementCount"].WideToLongSigned();
 unk38=ParsePrimitiveType(attrs[L"PrimitiveType"].c_str());
 unk30=attrs[L"IndexCount"].WideToLongSigned();
 unk34=ParseIndexFormat(attrs[L"IndexType"].c_str());
 if(StreamAttrContains(attrs, L"Frequency") && !(frequency=attrs[L"Frequency"]).empty()) unk54=frequency.WideToLongSigned();
}
