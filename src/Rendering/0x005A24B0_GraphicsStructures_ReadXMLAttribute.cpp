#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern std::wstring g_emptyString;

class GraphicsStructures {
public:
    static void __stdcall ReadXMLAttribute(void* node, void* out);
};

// FUNCTION: 0x005A24B0
void __stdcall GraphicsStructures::ReadXMLAttribute(void* node, void* out)
{
    {
        std::wstring name(L"AttributeName");
        void* v = &((XML_Document_Node*)node)->GetAttribute((ECBase::ECString&)name, (ECBase::ECString&)g_emptyString);
        ((Gff4::FlatRef*)out)->SetStringField(0x17a1, v);
    }
    {
        std::wstring name(L"SourceName");
        void* v = &((XML_Document_Node*)node)->GetAttribute((ECBase::ECString&)name, (ECBase::ECString&)g_emptyString);
        ((Gff4::FlatRef*)out)->SetStringField(0x17a2, v);
    }
}
