#include <windows.h>
#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)

#include "Gff4/FlatRef.h"
extern std::wstring g_emptyString;

class String {
public:
    int WideToLong();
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
        void* text = &xml->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString);
        flat = (Gff4::FlatRef*)out;
        flat->SetStringField(6000, text);
    }
    std::wstring hookName(L"HookID");
    *(unsigned char*)&node = (unsigned char)((String*)&xml->GetAttribute((const ECBase::ECString&)hookName, (ECBase::ECString&)g_emptyString))->WideToLong();
    int tv[4];
    flat->SetByteField(((Gff4::TemplateView*)flat->GetTemplateView(tv))->FindFieldById(0x185b), (unsigned char*)&node);
}
