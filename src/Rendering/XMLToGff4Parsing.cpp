// XML stream parsing and vertex declarations (0x005B3AF0..0x005B4D80).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/StreamData.h"
#include "GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h"
#include "XML_Document_Node.h"
#include "WideStringStream.h"
#include "ECBase/ECString.h"
#include "Math/Vector3.h"
#include <d3d9.h>
#include <istream>
#include <utility>
#include <vector>

extern ECBase::ECString g_emptyString;

// The engine's wide-stream byte extractor reads an int and stores its low byte.
std::wistream &__cdecl FUN_004D29F0(std::wistream &stream, unsigned char &value);

// FUNCTION: 0x005B3AF0
int __cdecl GraphicsStructures::ParseVertexSemantic(ECBase::ECString *semanticName)
{
    if (semanticName->EqualsNoCase(L"POSITION"))
        return D3DDECLUSAGE_POSITION;
    if (semanticName->EqualsNoCase(L"BLENDWEIGHT"))
        return D3DDECLUSAGE_BLENDWEIGHT;
    if (semanticName->EqualsNoCase(L"BLENDINDICES"))
        return D3DDECLUSAGE_BLENDINDICES;
    if (semanticName->EqualsNoCase(L"NORMAL"))
        return D3DDECLUSAGE_NORMAL;
    if (semanticName->EqualsNoCase(L"PSIZE"))
        return D3DDECLUSAGE_PSIZE;
    if (semanticName->EqualsNoCase(L"TEXCOORD"))
        return D3DDECLUSAGE_TEXCOORD;
    if (semanticName->EqualsNoCase(L"TANGENT"))
        return D3DDECLUSAGE_TANGENT;
    if (semanticName->EqualsNoCase(L"BINORMAL"))
        return D3DDECLUSAGE_BINORMAL;
    if (semanticName->EqualsNoCase(L"TESSFACTOR"))
        return D3DDECLUSAGE_TESSFACTOR;
    if (semanticName->EqualsNoCase(L"POSITIONT"))
        return D3DDECLUSAGE_POSITIONT;
    if (semanticName->EqualsNoCase(L"COLOR"))
        return D3DDECLUSAGE_COLOR;
    if (semanticName->EqualsNoCase(L"FOG"))
        return D3DDECLUSAGE_FOG;
    if (semanticName->EqualsNoCase(L"DEPTH"))
        return D3DDECLUSAGE_DEPTH;
    return semanticName->EqualsNoCase(L"SAMPLE") ? D3DDECLUSAGE_SAMPLE : -1;
}

// FUNCTION: 0x005B3C40
int __cdecl GraphicsStructures::ParseVertexElementType(ECBase::ECString *typeName)
{
    if (typeName->EqualsNoCase(L"FLOAT1"))
        return D3DDECLTYPE_FLOAT1;
    if (typeName->EqualsNoCase(L"FLOAT2"))
        return D3DDECLTYPE_FLOAT2;
    if (typeName->EqualsNoCase(L"FLOAT3"))
        return D3DDECLTYPE_FLOAT3;
    if (typeName->EqualsNoCase(L"FLOAT4"))
        return D3DDECLTYPE_FLOAT4;
    if (typeName->EqualsNoCase(L"COLOR"))
        return D3DDECLTYPE_D3DCOLOR;
    if (typeName->EqualsNoCase(L"UBYTE4"))
        return D3DDECLTYPE_UBYTE4;
    if (typeName->EqualsNoCase(L"SHORT2"))
        return D3DDECLTYPE_SHORT2;
    if (typeName->EqualsNoCase(L"SHORT4"))
        return D3DDECLTYPE_SHORT4;
    if (typeName->EqualsNoCase(L"UBYTE4N"))
        return D3DDECLTYPE_UBYTE4N;
    if (typeName->EqualsNoCase(L"SHORT2N"))
        return D3DDECLTYPE_SHORT2N;
    if (typeName->EqualsNoCase(L"SHORT4N"))
        return D3DDECLTYPE_SHORT4N;
    if (typeName->EqualsNoCase(L"USHORT2N"))
        return D3DDECLTYPE_USHORT2N;
    if (typeName->EqualsNoCase(L"USHORT4N"))
        return D3DDECLTYPE_USHORT4N;
    if (typeName->EqualsNoCase(L"UDEC3"))
        return D3DDECLTYPE_UDEC3;
    if (typeName->EqualsNoCase(L"DEC3N"))
        return D3DDECLTYPE_DEC3N;
    if (typeName->EqualsNoCase(L"FLOAT16_2"))
        return D3DDECLTYPE_FLOAT16_2;
    if (typeName->EqualsNoCase(L"FLOAT16_4"))
        return D3DDECLTYPE_FLOAT16_4;
    return -1;
}

// FUNCTION: 0x005B3DD0
int GraphicsStructures::ParsePrimitiveType(ECBase::ECString *primitiveType)
{
    return primitiveType->EqualsNoCase(L"TRIANGLES") ? 0 : -1;
}

// FUNCTION: 0x005B3DF0
int GraphicsStructures::ParseIndexType(ECBase::ECString *indexType)
{
    if (indexType->EqualsNoCase(L"Index32"))
        return 1;
    return indexType->EqualsNoCase(L"Index16") ? 0 : -1;
}

// From src/Rendering/0x005B3E30_GraphicsStructures_ReadByteFromStream.cpp
// FUNCTION: 0x005B3E30
void *GraphicsStructures::XMLToGff4Converter::ReadByteFromStream(std::wistream &stream, unsigned char &out)
{
    return &FUN_004D29F0(stream, out);
}

// FUNCTION: 0x005B3EB0 std::vector<unsigned short>::resize
// FUNCTION: 0x005B3F60
template <> ECBase::ECDynArray<unsigned short>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count);
}

// From src/Rendering/0x005B3FC0_GraphicsStructures_StreamData_StreamData.cpp
// FUNCTION: 0x005B3FC0
GraphicsStructures::StreamData::StreamData()
    : kind(0), semantic(-1), elementType(-1), indexType(-1), count(0), primitiveType(0), instance(0), looping(0),
      frequency(1)
{
}

// FUNCTION: 0x005B4060
void GraphicsStructures::XMLToGff4Converter::ReadVector3FromStream(WideStringStream *stream, float *out)
{
    for (int i = 0; i < 3 && !stream->AtEnd(); ++i)
        stream->stream >> out[i];
    out[3] = 0.0f;
}

// FUNCTION: 0x005B40A0
void GraphicsStructures::XMLToGff4Converter::ReadVector4FromStream(WideStringStream *stream, float *out)
{
    for (int i = 0; i < 4 && !stream->AtEnd(); ++i)
        stream->stream >> out[i];
}

// FUNCTION: 0x005B40E0
void GraphicsStructures::XMLToGff4Converter::ReadMatrix4FromStream(WideStringStream *stream, float *out)
{
    for (int i = 0; i < 16 && !stream->AtEnd(); ++i)
        stream->stream >> out[i];
}

// FUNCTION: 0x005B4120
void GraphicsStructures::XMLToGff4Converter::ReadIntAndVector3FromStream(void *streamPtr, void *out)
{
    WideStringStream *stream = static_cast<WideStringStream *>(streamPtr);
    std::pair<unsigned int, Vector3> *drive = static_cast<std::pair<unsigned int, Vector3> *>(out);
    stream->stream >> drive->first;
    stream->stream >> drive->second.x;
    stream->stream >> drive->second.y;
    stream->stream >> drive->second.z;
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
void GraphicsStructures::XMLToGff4Converter::ReadUShortListFromStream(WideStringStream *stream,
                                                                      std::vector<unsigned short> *v)
{
    unsigned short value;
    while (!stream->AtEnd())
    {
        stream->stream >> value;
        v->push_back(value);
    }
}

// FUNCTION: 0x005B4340
void GraphicsStructures::XMLToGff4Converter::ReadFloatFromStream(std::wistream *stream, float *out)
{
    *stream >> *out;
}

// FUNCTION: 0x005B4360
void GraphicsStructures::XMLToGff4Converter::ParseVector3Text(const ECBase::ECString &text, float *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadVector3FromStream(&ss, out);
}

// FUNCTION: 0x005B4400
void GraphicsStructures::XMLToGff4Converter::ParseVector4Text(const ECBase::ECString &text, float *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadVector4FromStream(&ss, out);
}

// FUNCTION: 0x005B44A0
void GraphicsStructures::XMLToGff4Converter::ParseMatrix4Text(const ECBase::ECString &text, float *out)
{
    WideStringStream stream;
    stream.ResetWideStringStream(text);
    ReadMatrix4FromStream(&stream, out);
}

// FUNCTION: 0x005B4540
void GraphicsStructures::XMLToGff4Converter::ParseIntListText(const ECBase::ECString &text,
                                                              std::vector<unsigned int> *intVector)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadIntListFromStream(&ss, intVector);
}

// FUNCTION: 0x005B45E0
void GraphicsStructures::XMLToGff4Converter::ParseFloatText(const ECBase::ECString &text, float *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadFloatFromStream(&ss.stream, out);
}

// FUNCTION: 0x005B4680
void GraphicsStructures::XMLToGff4Converter::ParseFloatListText(const ECBase::ECString &text,
                                                                std::vector<float> *floatVector)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadFloatListFromStream(&ss, floatVector);
}

// FUNCTION: 0x005B4720
void GraphicsStructures::XMLToGff4Converter::ParseIntAndVector3Text(const ECBase::ECString &text, void *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadIntAndVector3FromStream(&ss, out);
}

// FUNCTION: 0x005B47C0
void GraphicsStructures::XMLToGff4Converter::ReadFloatsFromStream(void *streamPtr, int count, float *out)
{
    WideStringStream *stream = static_cast<WideStringStream *>(streamPtr);
    for (int i = 0; i < count; ++i)
        stream->stream >> out[i];
}

// FUNCTION: 0x005B47F0
void GraphicsStructures::XMLToGff4Converter::ParseFloatsText(const ECBase::ECString &text, int count, float *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadFloatsFromStream(&ss, count, out);
}

// FUNCTION: 0x005B48A0
GraphicsStructures::StreamData *GraphicsStructures::XMLToGff4Converter::ReadXMLStreamData(XML_Document_Node *xmlNode)
{
    StreamData *data = new StreamData();
    if (data == 0)
        return 0;
    ECBase::ECString attributeValue;
    if (xmlNode->GetAttribute(L"Semantic", g_emptyString).EqualsNoCase(L"Indices"))
    {
        data->kind = 1;
        data->indexType = ParseIndexType(&xmlNode->GetAttribute(L"IndexType", g_emptyString));
        data->count = xmlNode->GetAttribute(L"IndexCount", g_emptyString).WideToLongSigned();
        attributeValue = xmlNode->GetAttribute(L"PrimitiveType", g_emptyString);
        if (attributeValue.length() > 0)
            data->primitiveType = ParsePrimitiveType(&attributeValue);
        WideStringStream stream;
        stream.ResetWideStringStream(xmlNode->GetText());
        switch (data->indexType)
        {
        case 0:
            ReadUShortListFromStream(&stream, &data->indices);
            break;
        case 1:
            ReadIntListFromStream(&stream, &data->vec30);
            break;
        default:
            delete data;
            data = 0;
            break;
        }
    }
    else
    {
        data->kind = 2;
        data->semantic = ParseVertexSemantic(&xmlNode->GetAttribute(L"Semantic", g_emptyString));
        data->elementType = ParseVertexElementType(&xmlNode->GetAttribute(L"Type", g_emptyString));
        data->count = xmlNode->GetAttribute(L"ElementCount", g_emptyString).WideToLongSigned();
        if (xmlNode->GetAttribute(L"Looping", g_emptyString).WideToLongSigned() != 0)
            data->looping = 1;
        if (xmlNode->GetAttribute(L"Instance", g_emptyString).WideToLongSigned() != 0)
            data->instance = 1;
        attributeValue = xmlNode->GetAttribute(L"Frequency", g_emptyString);
        if (attributeValue.length() > 0)
            data->frequency = attributeValue.WideToLongSigned();
        WideStringStream stream;
        stream.ResetWideStringStream(xmlNode->GetText());
        switch (data->elementType)
        {
        case D3DDECLTYPE_FLOAT1:
        case D3DDECLTYPE_FLOAT2:
        case D3DDECLTYPE_FLOAT3:
        case D3DDECLTYPE_FLOAT4:
            ReadFloatListFromStream(&stream, &data->points);
            break;
        default:
            delete data;
            data = 0;
            break;
        }
    }
    data->name50 = xmlNode->GetText();
    return data;
}

// FUNCTION: 0x005B4D80
bool GraphicsStructures::MaterialObjectInstancePropertiesBuilder::EndChildElement(const wchar_t *,
                                                                                  XMLParser3000::XMLNodeBuilder *,
                                                                                  bool *handled)
{
    *handled = false;
    return true;
}
