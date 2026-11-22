#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)

extern std::wstring g_emptyString;

class String {
public:
    int WideToLong();
};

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
    xmlNode = (void*)((String*)&((XML_Document_Node*)xmlNode)->GetAttribute((const ECBase::ECString&)name, (ECBase::ECString&)g_emptyString))->WideToLong();
    flat->SetDwordField(((Gff4::TemplateView*)flat->GetTemplateView(tmp))->FindFieldById(0x1797), (unsigned int*)&xmlNode);
}
