#include <windows.h>
#include <Gff4/TemplateView.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t* text);
    ~wstring();
    int pad[7];
};
}

// Preserve the attribute-name temporary through the complete field-write expression.
__forceinline const std::wstring& AttributeName(const std::wstring& name)
{
    return name;
}

extern std::wstring g_emptyString;

class String {
public:
    int WideToLongSigned();
    float WideToFloat();
    int pad0[5];
    int length;
};

class XML_Document_Node {
public:
    std::wstring& GetAttribute(const std::wstring& name, std::wstring& defaultValue);
};

namespace Gff4 {
class FlatRef {
public:
    void SetStringField(unsigned int fieldId, const std::wstring* text);
    TemplateView* GetTemplateView(TemplateView* out);
    void SetDwordField(void* field, const unsigned int* v);
    void SetFloatField(void* field, const float* v);
    void SetDword4Field(void* field, const unsigned int* src);
    void SetByteField(void* fieldRef, const unsigned char* value);

    __forceinline void WriteDword(unsigned id, const unsigned int* value)
    {
        TemplateView key;
        SetDwordField(GetTemplateView(&key)->FindFieldById(id), value);
    }

    __forceinline void WriteFloat(unsigned id, const float* value)
    {
        TemplateView key;
        SetFloatField(GetTemplateView(&key)->FindFieldById(id), value);
    }

    __forceinline void WriteDword4(unsigned id, const float* value)
    {
        TemplateView key;
        SetDword4Field(GetTemplateView(&key)->FindFieldById(id), reinterpret_cast<const unsigned int*>(value));
    }

    __forceinline void WriteByte(unsigned id, const unsigned char* value)
    {
        TemplateView key;
        SetByteField(GetTemplateView(&key)->FindFieldById(id), value);
    }

};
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
            this->ParseVector3Text(node->GetAttribute(name, g_emptyString), colour);
        }
        float v[4];
        v[0] = colour[0];
        v[1] = colour[1];
        v[2] = colour[2];
        v[3] = 1.0f;
        {
            std::wstring name(L"Name");
            out->SetStringField(6000, &node->GetAttribute(name, g_emptyString));
        }
        String* idStr;
        {
            std::wstring name(L"ID");
            idStr = (String*)&node->GetAttribute(name, g_emptyString);
        }
        {
            if (idStr->length != 0) {
                unsigned int id = idStr->WideToLongSigned();
                out->WriteDword(0x1774, &id);
            }
        }
        out->WriteDword4(0x1777, v);
    }
    {
        std::wstring name(L"Radius");
        float f = ((String*)&node->GetAttribute(name, g_emptyString))->WideToFloat();
        out->WriteFloat(0x1778, &f);
    }
    {
        std::wstring name(L"IntensityVariation");
        float f = ((String*)&node->GetAttribute(name, g_emptyString))->WideToFloat();
        out->WriteFloat(0x1869, &f);
    }
    {
        std::wstring name(L"IntensityPeriod");
        float f = ((String*)&node->GetAttribute(name, g_emptyString))->WideToFloat();
        out->WriteFloat(0x186a, &f);
    }
    {
        std::wstring name(L"IntensityPeriodDelta");
        float f = ((String*)&node->GetAttribute(name, g_emptyString))->WideToFloat();
        out->WriteFloat(0x186b, &f);
    }
    out->WriteByte(0x1779,
        &(b = flag ? true : ((String*)&node->GetAttribute(AttributeName(L"IsStatic"), g_emptyString))->WideToLongSigned() != 0));
    {
        std::wstring name(L"AffectsDomain");
        out->WriteByte(0x1898,
            &(b = (unsigned char)((String*)&node->GetAttribute(name, g_emptyString))->WideToLongSigned()));
    }
    {
        std::wstring name(L"UseVariationTint");
        out->WriteByte(0x18c4,
            &(b = ((String*)&node->GetAttribute(name, g_emptyString))->WideToLongSigned() != 0));
    }
    {
        std::wstring name(L"Version");
        out->WriteByte(0x18c9,
            &(b = (unsigned char)((String*)&node->GetAttribute(name, g_emptyString))->WideToLongSigned()));
    }
    String* occ;
    {
        std::wstring name(L"CanBeOccluded");
        occ = (String*)&node->GetAttribute(name, g_emptyString);
    }
    if (occ->length == 0) {
        b = 0;
        out->WriteByte(0x18c3, &b);
    } else {
        b = occ->WideToLongSigned() != 0;
        out->WriteByte(0x18c3, &b);
    }
}

