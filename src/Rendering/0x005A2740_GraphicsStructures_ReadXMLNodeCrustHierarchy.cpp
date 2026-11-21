#include <windows.h>

namespace std {
template<class T> struct char_traits;
template<class T> class allocator;
template<class T, class Traits, class Alloc> class basic_string;
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    int pad[7];
    basic_string(const wchar_t*);
    ~basic_string();
};
}
#include "Gff4/FlatRef.h"
extern std::wstring g_emptyString;

class String {
public:
    int WideToLong();
};

class XML_Document_Node {
public:
    String* GetAttribute(const std::wstring& name, const std::wstring& defaultValue);
};

class GraphicsStructures {
public:
    void ReadXMLNodeCrustHierarchy(void* node, void* out);
};

void Gff4::FlatRef::SetByteField(void* field, const unsigned char* value) {
    if (field) *(unsigned char*)GetFieldPtr(field) = *value;
}

// FUNCTION: 0x005A2740
void GraphicsStructures::ReadXMLNodeCrustHierarchy(void* node, void* out)
{
    Gff4::FlatRef* flat;
    XML_Document_Node* xml;
    {
        std::wstring name(L"Name");
        xml = (XML_Document_Node*)node;
        void* text = xml->GetAttribute(name, g_emptyString);
        flat = (Gff4::FlatRef*)out;
        flat->SetStringField(6000, text);
    }
    std::wstring hookName(L"HookID");
    *(unsigned char*)&node = (unsigned char)xml->GetAttribute(hookName, g_emptyString)->WideToLong();
    int tv[4];
    flat->SetByteField(((Gff4::TemplateView*)flat->GetTemplateView(tv))->FindFieldById(0x185b), (unsigned char*)&node);
}
