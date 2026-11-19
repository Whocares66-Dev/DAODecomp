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
class FlatRef {
public:
    void SetStringField(unsigned int fieldId, void* text);
};
}

class XML_Document_Node {
public:
    void* GetAttribute(const void* name, void* defaultValue);
};

class GraphicsStructures {
public:
    static void __stdcall ReadXMLNodeTerrain(void* node, void* out);
};

// FUNCTION: 0x005A2360
void __stdcall GraphicsStructures::ReadXMLNodeTerrain(void* node, void* out)
{
    XML_Document_Node* n = (XML_Document_Node*)node;
    Gff4::FlatRef* f = (Gff4::FlatRef*)out;
    {
        std::wstring name(L"Name");
        f->SetStringField(6000, n->GetAttribute(&name, &g_emptyString));
    }
    {
        std::wstring name(L"ID");
        f->SetStringField(0x1774, n->GetAttribute(&name, &g_emptyString));
    }
    {
        std::wstring name(L"MaterialObject");
        f->SetStringField(0x1771, n->GetAttribute(&name, &g_emptyString));
    }
    {
        std::wstring name(L"MaterialLibrary");
        f->SetStringField(0x1772, n->GetAttribute(&name, &g_emptyString));
    }
}
