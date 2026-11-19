namespace std {
struct wstring {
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
    void* GetAttribute(const std::wstring& name, const std::wstring& defaultValue);
};

class GraphicsStructures {
public:
    static void __stdcall ReadXMLAttribute(void* node, void* out);
};

// FUNCTION: 0x005A24B0
void __stdcall GraphicsStructures::ReadXMLAttribute(void* node, void* out)
{
    {
        std::wstring name(L"AttributeName");
        void* v = ((XML_Document_Node*)node)->GetAttribute(name, g_emptyString);
        ((Gff4::FlatRef*)out)->SetStringField(0x17a1, v);
    }
    {
        std::wstring name(L"SourceName");
        void* v = ((XML_Document_Node*)node)->GetAttribute(name, g_emptyString);
        ((Gff4::FlatRef*)out)->SetStringField(0x17a2, v);
    }
}
