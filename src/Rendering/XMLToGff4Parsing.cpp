#include "GraphicsStructures/XMLToGff4Converter.h"
#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"
#include "Gff4/TemplateView.h"
#include "WideStringStream.h"

// FUNCTION: 0x00596AA0
int GraphicsStructures::XMLToGff4Converter::ParseEmitterType(void *name)
{
    return ((ECBase::ECString *)name)->EqualsNoCase(L"Explosion") != 0;
}

// FUNCTION: 0x00596AC0
unsigned char GraphicsStructures::XMLToGff4Converter::ParseFlipbookType(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    unsigned char r = 0;
    if (s->EqualsNoCase(L"ContactSheet"))
    {
        r = 1;
    }
    else if (s->EqualsNoCase(L"Volume"))
    {
        r = 2;
    }
    return r;
}

// FUNCTION: 0x00596B00
int GraphicsStructures::XMLToGff4Converter::ParseOrientationBehavior(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"BillboardToEmitterZ"))
        return 1;
    if (s->EqualsNoCase(L"BillboardToWorldZ"))
        return 2;
    if (s->EqualsNoCase(L"AlignedToParticleDirection"))
        return 3;
    return s->EqualsNoCase(L"AlignedToWorldZ") ? 4 : 0;
}

// FUNCTION: 0x00596B80
int GraphicsStructures::XMLToGff4Converter::ParseParticleInheritance(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"InheritFromEmitter"))
        return 1;
    if (s->EqualsNoCase(L"InheritFromParent"))
        return 2;
    if (s->EqualsNoCase(L"InheritFromObjectBase"))
        return 3;
    if (s->EqualsNoCase(L"InheritFromParentToolsetHack"))
        return 4;
    return s->EqualsNoCase(L"InheritFromObjectBaseToolsetHack") ? 5 : 0;
}

// FUNCTION: 0x00596C20
int GraphicsStructures::XMLToGff4Converter::ParseCollisionObjectType(const ECBase::ECString &staticValue,
                                                                     const ECBase::ECString &kinematicValue)
{
    ECBase::ECString *s = &const_cast<ECBase::ECString &>(staticValue);
    if (s->EqualsNoCase(L"true") != 0)
    {
        return 2;
    }
    ECBase::ECString *k = &const_cast<ECBase::ECString &>(kinematicValue);
    char r = k->EqualsNoCase(L"true");
    return (r != 0) ? 1 : 0;
}

// FUNCTION: 0x00596E40
int GraphicsStructures::XMLToGff4Converter::ParseCollisionGroup(const ECBase::ECString &groupName)
{
    ECBase::ECString &name = const_cast<ECBase::ECString &>(groupName);
    bool b;
    {
        b = name.EqualsNoCase("None");
    }
    if (b)
    {
        return 0;
    }
    {
        b = name.EqualsNoCase("Particles");
    }
    if (b)
    {
        return 1;
    }
    {
        b = name.EqualsNoCase("Cloth");
    }
    if (b)
    {
        return 2;
    }
    {
        b = name.EqualsNoCase("Creatures");
    }
    if (b)
    {
        return 3;
    }
    {
        b = name.EqualsNoCase("Controllers");
    }
    return b ? 4 : 0;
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

// FUNCTION: 0x005B4340
void GraphicsStructures::XMLToGff4Converter::ReadFloatFromStream(std::wistream *stream, float *out)
{
    *stream >> *out;
}

// FUNCTION: 0x005B4400
void GraphicsStructures::XMLToGff4Converter::ParseVector4Text(const ECBase::ECString &text, float *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadVector4FromStream(&ss, out);
}

// FUNCTION: 0x005B4360
void GraphicsStructures::XMLToGff4Converter::ParseVector3Text(const ECBase::ECString &text, float *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadVector3FromStream(&ss, out);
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

// FUNCTION: 0x005B47F0
void GraphicsStructures::XMLToGff4Converter::ParseFloatsText(const ECBase::ECString &text, int count, float *out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadFloatsFromStream(&ss, count, out);
}

#include <istream>

// The engine's wide-stream byte extractor reads an int and stores its low byte.
std::wistream &__cdecl FUN_004D29F0(std::wistream &stream, unsigned char &value);

namespace GraphicsStructures
{
// From src/Rendering/0x005B3E30_GraphicsStructures_ReadByteFromStream.cpp
// FUNCTION: 0x005B3E30
void *__stdcall ReadByteFromStream(std::wistream &stream, unsigned char &out)
{
    return &FUN_004D29F0(stream, out);
}
} // namespace GraphicsStructures

// FUNCTION: 0x005B44A0
void GraphicsStructures::XMLToGff4Converter::ParseMatrix4Text(const ECBase::ECString &text, float *out)
{
    WideStringStream stream;
    stream.ResetWideStringStream(text);
    ReadMatrix4FromStream(&stream, out);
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

// FUNCTION: 0x00598CB0
void GraphicsStructures::XMLToGff4Converter::ReadXMLCollisionObject(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    ECBase::ECString densityText;
    densityText = node->GetAttribute(L"Density", g_emptyString);
    SetCollisionFloat(ref, 0x17a8, densityText.empty() ? 10.0f : densityText.WideToFloat());

    SetCollisionDword(ref, 0x17a9,
                      ParseCollisionObjectType(node->GetAttribute(L"Static", g_emptyString),
                                               node->GetAttribute(L"Kinematic", g_emptyString)));
    SetCollisionDword(ref, 0x1865, ParseCollisionGroup(node->GetAttribute(L"CollisionGroup", g_emptyString)));
}
