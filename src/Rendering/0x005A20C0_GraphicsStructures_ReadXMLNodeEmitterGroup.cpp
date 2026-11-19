// Candidate for 0x005A20C0 GraphicsStructures::ReadXMLNodeEmitterGroup.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern wchar_t g_emptyString[];

namespace Gff4 {
class FlatRef {
public:
    void SetStringField(unsigned int fieldId, void* text);
};
}

class XML_Document_Node {
public:
    void* GetAttribute(const void* name, void* defaultValue);
};

namespace GraphicsStructures {

// FUNCTION: 0x005A20C0
void __stdcall ReadXMLNodeEmitterGroup(void* node, void* out)
{
    XML_Document_Node* n = (XML_Document_Node*)node;
    Gff4::FlatRef* ref = (Gff4::FlatRef*)out;
    {
        std::wstring name(L"Name");
        void* text = n->GetAttribute(&name, g_emptyString);
        ref->SetStringField(0x1770, text);
    }
    {
        std::wstring name(L"MaterialObject");
        void* text = n->GetAttribute(&name, g_emptyString);
        ref->SetStringField(0x1771, text);
    }
}

}
