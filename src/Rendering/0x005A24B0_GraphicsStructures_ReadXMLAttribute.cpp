#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

class GraphicsStructures {
public:
    static void __stdcall ReadXMLAttribute(void* node, void* out);
};

// FUNCTION: 0x005A24B0
void __stdcall GraphicsStructures::ReadXMLAttribute(void* node, void* out)
{
    {
        ((Gff4::FlatRef*)out)->SetStringField(0x17a1, (&((XML_Document_Node*)node)->GetAttribute(L"AttributeName", g_emptyString)));
    }
    {
        ((Gff4::FlatRef*)out)->SetStringField(0x17a2, (&((XML_Document_Node*)node)->GetAttribute(L"SourceName", g_emptyString)));
    }
}
