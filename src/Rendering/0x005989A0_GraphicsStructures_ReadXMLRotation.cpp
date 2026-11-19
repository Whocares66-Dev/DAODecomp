namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    TemplateView* GetTemplateView(void* out);
    void SetFloat4Field(void* field, const float* src);
};
}

class XML_Document_Node {
public:
    std::wstring GetText();
};

class GraphicsStructures {
public:
    int unk0;
    void ParseVector4Text(const std::wstring& text, float* out);
    void ReadXMLRotation(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x005989A0
void GraphicsStructures::ReadXMLRotation(void* xmlNode, void* flatRef)
{
    float v[4];
    int view[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    ParseVector4Text(((XML_Document_Node*)xmlNode)->GetText(), v);
    ((Gff4::FlatRef*)flatRef)->SetFloat4Field(
        ((Gff4::FlatRef*)flatRef)->GetTemplateView(view)->FindFieldById(0x17a0),
        v);
}
