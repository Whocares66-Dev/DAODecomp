namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

extern const wchar_t g_emptyString[];

namespace Gff4 {
class FlatRef {
public:
    void SetStringField(unsigned int fieldId, void* text);
};
}

class XML_Document_Node {
public:
    void* GetAttribute(std::wstring* name, const wchar_t* defaultValue);
};

namespace GraphicsStructures {
class GraphicsStructures {
public:
    void ReadXMLNamedNode(void* node, void* out);
};
}

// FUNCTION: 0x005A2830
void GraphicsStructures::GraphicsStructures::ReadXMLNamedNode(void* node, void* out)
{
    std::wstring name(L"Name");
    XML_Document_Node* n = (XML_Document_Node*)node;
    void* text = n->GetAttribute(&name, g_emptyString);
    Gff4::FlatRef* ref = (Gff4::FlatRef*)out;
    ref->SetStringField(6000, text);
}
