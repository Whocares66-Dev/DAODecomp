namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern std::wstring g_emptyString;

class String {
public:
    int WideToLongSigned();
    float WideToFloat();
};

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    void* GetFieldPtr(void* field);
    void SetStringField(unsigned int fieldId, void* text);
    void SetFloatField(void* field, const float* v);
    void SetByteField(void* fieldRef, const unsigned char* value);
    void* GetTemplateView(void* out);
};
}

class XML_Document_Node {
public:
    void* GetAttribute(const void* name, void* defaultValue);
};

class GraphicsStructures {
public:
    void ReadXMLNodeWeapontrail(XML_Document_Node* node, Gff4::FlatRef* out);
};

void Gff4::FlatRef::SetFloatField(void* field, const float* value) {
    if (field) *(float*)GetFieldPtr(field) = *value;
}
void Gff4::FlatRef::SetByteField(void* field, const unsigned char* value) {
    if (field) *(unsigned char*)GetFieldPtr(field) = *value;
}

// FUNCTION: 0x0059F100
void GraphicsStructures::ReadXMLNodeWeapontrail(XML_Document_Node* node, Gff4::FlatRef* out)
{
    {
        std::wstring name(L"Name");
        ((Gff4::FlatRef*)out)->SetStringField(6000, ((XML_Document_Node*)node)->GetAttribute(&name, &g_emptyString));
    }
    {
        std::wstring name(L"MaterialObject");
        ((Gff4::FlatRef*)out)->SetStringField(6001, ((XML_Document_Node*)node)->GetAttribute(&name, &g_emptyString));
    }
    {
        std::wstring name(L"SegmentLength");
        union { float v; bool b; } value;
        value.v = ((String*)((XML_Document_Node*)node)->GetAttribute(&name, &g_emptyString))->WideToFloat();
        int tv[4];
        ((Gff4::FlatRef*)out)->SetFloatField(((Gff4::TemplateView*)((Gff4::FlatRef*)out)->GetTemplateView(tv))->FindFieldById(0x1894), &value.v);
    }
    {
        std::wstring name(L"Duration");
        union { float v; bool b; } value;
        value.v = ((String*)((XML_Document_Node*)node)->GetAttribute(&name, &g_emptyString))->WideToFloat();
        int tv[4];
        ((Gff4::FlatRef*)out)->SetFloatField(((Gff4::TemplateView*)((Gff4::FlatRef*)out)->GetTemplateView(tv))->FindFieldById(0x1895), &value.v);
    }
    {
        union { float v; bool b; } value;
        std::wstring name(L"UseVariationTint");
        value.b = ((String*)((XML_Document_Node*)node)->GetAttribute(&name, &g_emptyString))->WideToLongSigned() != 0;
        int tv[4];
        ((Gff4::FlatRef*)out)->SetByteField(((Gff4::TemplateView*)((Gff4::FlatRef*)out)->GetTemplateView(tv))->FindFieldById(0x18c4), (const unsigned char*)&value.b);
    }
}

