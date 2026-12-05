// The original translation unit of the object 0x005B3E30..0x005B4F70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "dao_vc8_intrin.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/StreamData.h"
#include "GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h"
#include "XML_Document_Node.h"
#include "WideStringStream.h"
#include "ECBase/ECString.h"
#include <istream>
#include <utility>
#include <vector>

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<unsigned short> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

extern ECBase::ECString g_emptyString;

// The engine's wide-stream byte extractor reads an int and stores its low byte.
std::wistream &__cdecl FUN_004D29F0(std::wistream &stream, unsigned char &value);

// From src/Rendering/0x005B3E30_GraphicsStructures_ReadByteFromStream.cpp
// FUNCTION: 0x005B3E30
void *GraphicsStructures::XMLToGff4Converter::ReadByteFromStream(std::wistream &stream, unsigned char &out)
{
    return &FUN_004D29F0(stream, out);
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

// FUNCTION: 0x005B40A0
void GraphicsStructures::XMLToGff4Converter::ReadVector4FromStream(void *input, float *out)
{
    WideStringStream *stream = static_cast<WideStringStream *>(input);
    float *p = out;
    int i = 0;
    do
    {
        if (stream->AtEnd())
        {
            return;
        }
        stream->stream >> *p;
        i = i + 1;
        p = p + 1;
    } while (i < 4);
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
void GraphicsStructures::XMLToGff4Converter::ParseIntListText(const ECBase::ECString &text, void *intVector)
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
void GraphicsStructures::XMLToGff4Converter::ParseFloatListText(const ECBase::ECString &text, void *floatVector)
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

// FUNCTION: 0x005B47F0
void GraphicsStructures::XMLToGff4Converter::ParseFloatsText(const ECBase::ECString &text, int count, float *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadFloatsFromStream(&ss, count, out);
}

extern ECBase::ECString g_emptyString;

static __forceinline void SetCollisionFloat(Gff4::FlatRef *ref, unsigned int fieldId, const float &value)
{
    ref->SetFloatField(ref->GetTemplateView().FindFieldById(fieldId), &value);
}

static __forceinline void SetCollisionDword(Gff4::FlatRef *ref, unsigned int fieldId, const unsigned int &value)
{
    ref->SetDwordField(ref->GetTemplateView().FindFieldById(fieldId), &value);
}

__declspec(noinline) inline void Gff4::FlatRef::SetDwordField(void *field, const unsigned int *v)
{
    if (field)
    {
        unsigned int *p = (unsigned int *)GetFieldPtr(field);
        *p = *v;
    }
}

// FUNCTION: 0x005B48A0
GraphicsStructures::StreamData *GraphicsStructures::XMLToGff4Converter::ReadXMLStreamData(void *xmlNode)
{
    struct ReadContext
    {
        __forceinline ReadContext(XML_Document_Node *source, XMLToGff4Converter *owner) : node(source), reader(owner)
        {
        }
        XML_Document_Node *node;
        XMLToGff4Converter *reader;
    } context(static_cast<XML_Document_Node *>(xmlNode), this);
    _ReadWriteBarrier();
    StreamData *data = new StreamData();
    if (data == 0)
        return 0;
    ECBase::ECString attributeValue;
    if (context.node->GetAttribute(L"Semantic", g_emptyString).EqualsNoCase(L"Indices"))
    {
        data->kind = 1;
        data->indexType = ParseIndexType(&context.node->GetAttribute(L"IndexType", g_emptyString));
        data->count = context.node->GetAttribute(L"IndexCount", g_emptyString).WideToLongSigned();
        attributeValue = context.node->GetAttribute(L"PrimitiveType", g_emptyString);
        if (attributeValue.length() > 0)
            data->primitiveType = ParsePrimitiveType(&attributeValue);
        WideStringStream stream;
        stream.ResetWideStringStream(context.node->GetText());
        switch (data->indexType)
        {
        case 0:
            context.reader->ReadUShortListFromStream(&stream, &data->indices);
            break;
        case 1:
            context.reader->ReadIntListFromStream(&stream, &data->vec30);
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
        data->semantic = ParseVertexSemantic(&context.node->GetAttribute(L"Semantic", g_emptyString));
        data->elementType = ParseVertexElementType(&context.node->GetAttribute(L"Type", g_emptyString));
        data->count = context.node->GetAttribute(L"ElementCount", g_emptyString).WideToLongSigned();
        if (context.node->GetAttribute(L"Looping", g_emptyString).WideToLongSigned() != 0)
            data->looping = 1;
        if (context.node->GetAttribute(L"Instance", g_emptyString).WideToLongSigned() != 0)
            data->instance = 1;
        attributeValue = context.node->GetAttribute(L"Frequency", g_emptyString);
        if (attributeValue.length() > 0)
            data->frequency = attributeValue.WideToLongSigned();
        WideStringStream stream;
        stream.ResetWideStringStream(context.node->GetText());
        if ((unsigned)data->elementType <= 3)
        {
            context.reader->ReadFloatListFromStream(&stream, &data->points);
        }
        else
        {
            delete data;
            data = 0;
        }
    }
    data->name50 = context.node->GetText();
    return data;
}

// FUNCTION: 0x005B4D80
bool GraphicsStructures::MaterialObjectInstancePropertiesBuilder::EndChildElement(const wchar_t *, void *,
                                                                                  bool *handled)
{
    *handled = false;
    return true;
}
