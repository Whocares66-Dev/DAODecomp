#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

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
        f->SetStringField(6000, &n->GetAttribute(L"Name", g_emptyString));
    }
    {
        f->SetStringField(0x1774, &n->GetAttribute(L"ID", g_emptyString));
    }
    {
        f->SetStringField(0x1771, &n->GetAttribute(L"MaterialObject", g_emptyString));
    }
    {
        f->SetStringField(0x1772, &n->GetAttribute(L"MaterialLibrary", g_emptyString));
    }
}
