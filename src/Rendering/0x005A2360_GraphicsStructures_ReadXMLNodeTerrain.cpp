#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern std::wstring g_emptyString;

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
        f->SetStringField(6000, &n->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString));
    }
    {
        std::wstring name(L"ID");
        f->SetStringField(0x1774, &n->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString));
    }
    {
        std::wstring name(L"MaterialObject");
        f->SetStringField(0x1771, &n->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString));
    }
    {
        std::wstring name(L"MaterialLibrary");
        f->SetStringField(0x1772, &n->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString));
    }
}
