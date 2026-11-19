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
    void SetFloatField(void* field, const float* v);
};
}

class XML_Document_Node {
public:
    std::wstring GetText();
};

class GraphicsStructures {
public:
    void ParseFloatText(const std::wstring& text, float* out);
    void ReadXMLScale(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x00598A50
void GraphicsStructures::ReadXMLScale(void* xmlNode, void* flatRef)
{
    int view[4];
    XML_Document_Node* n = (XML_Document_Node*)xmlNode;
    ParseFloatText(n->GetText(), (float*)&xmlNode);
    ((Gff4::FlatRef*)flatRef)->SetFloatField(
        ((Gff4::FlatRef*)flatRef)->GetTemplateView(view)->FindFieldById(0x1886),
        (float*)&xmlNode);
}
