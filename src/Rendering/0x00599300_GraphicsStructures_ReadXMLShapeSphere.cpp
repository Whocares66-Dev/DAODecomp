namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern std::wstring g_emptyString;

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    TemplateView* GetTemplateView(void* out);
    void SetFloatField(void* field, const float* v);
};
}

class String {
public:
    float WideToFloat();
};

class XML_Document_Node {
public:
    void* GetAttribute(const void* name, void* defaultValue);
};

namespace Math {
float __cdecl SphereVolume(float radius);
}

class GraphicsStructures {
public:
    int pad0[0x2f];
    float volume;
    void ReadXMLShapeSphere(void* xmlNode, void* flatRef);
};

__forceinline void SetFloat(Gff4::FlatRef* ref, unsigned id, float v)
{
    int view[4];
    ref->SetFloatField(ref->GetTemplateView(view)->FindFieldById(id), &v);
}

// FUNCTION: 0x00599300
void GraphicsStructures::ReadXMLShapeSphere(void* xmlNode, void* flatRef)
{
    XML_Document_Node* node = (XML_Document_Node*)xmlNode;
    {
        std::wstring name(L"Radius");
        String* sb = (String*)node->GetAttribute(&name, &g_emptyString);
        SetFloat((Gff4::FlatRef*)flatRef, 0x17b8, sb->WideToFloat());
    }
    {
        std::wstring name(L"Radius");
        String* sb = (String*)node->GetAttribute(&name, &g_emptyString);
        volume = Math::SphereVolume(sb->WideToFloat());
    }
}
