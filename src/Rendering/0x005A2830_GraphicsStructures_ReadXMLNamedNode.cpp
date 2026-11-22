#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
class GraphicsStructures {
public:
    void ReadXMLNamedNode(void* node, void* out);
};
}

// FUNCTION: 0x005A2830
void GraphicsStructures::GraphicsStructures::ReadXMLNamedNode(void* node, void* out)
{
    std::wstring name(L"Name");
    XML_Document_Node* n = (XML_Document_Node*)node;
    void* text = &n->GetAttribute((const ECBase::ECString&)name, g_emptyString);
    Gff4::FlatRef* ref = (Gff4::FlatRef*)out;
    ref->SetStringField(6000, text);
}
