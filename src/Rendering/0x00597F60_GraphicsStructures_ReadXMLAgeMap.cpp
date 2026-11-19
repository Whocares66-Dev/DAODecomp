namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern std::wstring g_emptyString;

class XML_Document_Node {
public:
    void* GetAttribute(std::wstring& name, std::wstring& defaultValue);
};

class String {
public:
    int WideToLong();
};

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    TemplateView* GetTemplateView(void* out);
    void SetDwordField(void* field, const unsigned int* v);
};
}

namespace GraphicsStructures {
class GraphicsStructures {
public:
    static void __stdcall ReadXMLAgeMap(void* xmlNode, void* flatRef);
};
}

// FUNCTION: 0x00597F60
void __stdcall GraphicsStructures::GraphicsStructures::ReadXMLAgeMap(void* xmlNode, void* flatRef)
{
    std::wstring name(L"Count");
    int tmp[4];
    Gff4::FlatRef* flat = (Gff4::FlatRef*)flatRef;
    xmlNode = (void*)((String*)((XML_Document_Node*)xmlNode)->GetAttribute(name, g_emptyString))->WideToLong();
    flat->SetDwordField(flat->GetTemplateView(tmp)->FindFieldById(0x1797), (unsigned int*)&xmlNode);
}
