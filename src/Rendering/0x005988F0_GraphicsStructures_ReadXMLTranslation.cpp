#include <windows.h>

namespace std {
class wstring {
public:
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    int pad[3];
    ~wstring();
};
}

class XML_Document_Node {
public:
    std::wstring GetText();
};

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    void* GetTemplateView(void* out);
    void SetVector4Field(void* fieldRef, const float* value);
};
}

class GraphicsStructures {
public:
    void ParseVector4Text(const std::wstring& text, float* out);
    void ReadXMLTranslation(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x005988F0
void GraphicsStructures::ReadXMLTranslation(void* xmlNode, void* flatRef)
{
    int tmp[4];
    __declspec(align(16)) float value[4];
    value[0] = 0.0f;
    value[1] = 0.0f;
    value[2] = 0.0f;
    value[3] = 1.0f;
    this->ParseVector4Text(((XML_Document_Node*)xmlNode)->GetText(), value);
    Gff4::FlatRef* ref = (Gff4::FlatRef*)flatRef;
    ref->SetVector4Field(((Gff4::TemplateView*)ref->GetTemplateView(tmp))->FindFieldById(0x179f), value);
}
