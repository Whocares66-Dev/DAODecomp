#include "XML_Document_Node.h"  // verified class header (tools/adopt.py)
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)

extern ECBase::ECString g_emptyString;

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
    int tmp[4];
    Gff4::FlatRef* flat = (Gff4::FlatRef*)flatRef;
    // One full expression, as the original: the literal's temporary string lives until SetDwordField has returned.
    flat->SetDwordField(((Gff4::TemplateView*)flat->GetTemplateView(tmp))->FindFieldById(0x1797),
        (unsigned int*)&(xmlNode = (void*)((String*)&((XML_Document_Node*)xmlNode)->GetAttribute(L"Count", g_emptyString))->WideToLong()));
}
