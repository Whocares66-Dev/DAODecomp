#include <windows.h>
#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

// Preserve the attribute-name temporary through the complete field-write expression.
__forceinline const std::wstring& AttributeName(const std::wstring& name)
{
    return name;
}

extern ECBase::ECString g_emptyString;

class String {
public:
    int WideToLongSigned();
    float WideToFloat();
    int pad0[5];
    int length;
};

// GetTemplateView writes the four-word view used by the field setters.
__forceinline void WriteDword(Gff4::FlatRef* out, unsigned id, const unsigned int* value)
{
    unsigned int key[4];
    out->SetDwordField(((Gff4::TemplateView*)out->GetTemplateView(key))->FindFieldById(id), value);
}

__forceinline void WriteFloat(Gff4::FlatRef* out, unsigned id, const float* value)
{
    unsigned int key[4];
    out->SetFloatField(((Gff4::TemplateView*)out->GetTemplateView(key))->FindFieldById(id), value);
}

__forceinline void WriteDword4(Gff4::FlatRef* out, unsigned id, const float* value)
{
    unsigned int key[4];
    out->SetDword4Field(((Gff4::TemplateView*)out->GetTemplateView(key))->FindFieldById(id), reinterpret_cast<const unsigned int*>(value));
}

__forceinline void WriteByte(Gff4::FlatRef* out, unsigned id, const unsigned char* value)
{
    unsigned int key[4];
    out->SetByteField(((Gff4::TemplateView*)out->GetTemplateView(key))->FindFieldById(id), value);
}

class GraphicsStructures {
public:
    void ParseVector3Text(const std::wstring& text, float* out);
    void ReadXMLNodeLight(XML_Document_Node* node, Gff4::FlatRef* out, bool flag);
};

// FUNCTION: 0x0059F320
void GraphicsStructures::ReadXMLNodeLight(XML_Document_Node* node, Gff4::FlatRef* out, bool flag)
{
    unsigned char b;
    {
        __declspec(align(16)) float colour[4];
        colour[0] = 0.0;
        colour[1] = 0.0;
        colour[2] = 0.0;
        {
            std::wstring name(L"Color");
            this->ParseVector3Text(node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString), colour);
        }
        float v[4];
        v[0] = colour[0];
        v[1] = colour[1];
        v[2] = colour[2];
        v[3] = 1.0f;
        {
            std::wstring name(L"Name");
            out->SetStringField(6000, &node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString));
        }
        String* idStr;
        {
            std::wstring name(L"ID");
            idStr = (String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString);
        }
        {
            if (idStr->length != 0) {
                unsigned int id = idStr->WideToLongSigned();
                WriteDword(out, 0x1774, &id);
            }
        }
        WriteDword4(out, 0x1777, v);
    }
    {
        std::wstring name(L"Radius");
        float f = ((String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString))->WideToFloat();
        WriteFloat(out, 0x1778, &f);
    }
    {
        std::wstring name(L"IntensityVariation");
        float f = ((String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString))->WideToFloat();
        WriteFloat(out, 0x1869, &f);
    }
    {
        std::wstring name(L"IntensityPeriod");
        float f = ((String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString))->WideToFloat();
        WriteFloat(out, 0x186a, &f);
    }
    {
        std::wstring name(L"IntensityPeriodDelta");
        float f = ((String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString))->WideToFloat();
        WriteFloat(out, 0x186b, &f);
    }
    WriteByte(out, 0x1779,
        &(b = flag ? true : ((String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(AttributeName(L"IsStatic")), g_emptyString))->WideToLongSigned() != 0));
    {
        std::wstring name(L"AffectsDomain");
        WriteByte(out, 0x1898,
            &(b = (unsigned char)((String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString))->WideToLongSigned()));
    }
    {
        std::wstring name(L"UseVariationTint");
        WriteByte(out, 0x18c4,
            &(b = ((String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString))->WideToLongSigned() != 0));
    }
    {
        std::wstring name(L"Version");
        WriteByte(out, 0x18c9,
            &(b = (unsigned char)((String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString))->WideToLongSigned()));
    }
    String* occ;
    {
        std::wstring name(L"CanBeOccluded");
        occ = (String*)&node->GetAttribute(static_cast<const ECBase::ECString&>(name), g_emptyString);
    }
    if (occ->length == 0) {
        b = 0;
        WriteByte(out, 0x18c3, &b);
    } else {
        b = occ->WideToLongSigned() != 0;
        WriteByte(out, 0x18c3, &b);
    }
}

