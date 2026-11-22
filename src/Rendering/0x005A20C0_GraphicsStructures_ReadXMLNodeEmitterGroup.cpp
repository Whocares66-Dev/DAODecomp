// Candidate for 0x005A20C0 GraphicsStructures::ReadXMLNodeEmitterGroup.

#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {

// FUNCTION: 0x005A20C0
void __stdcall ReadXMLNodeEmitterGroup(void* node, void* out)
{
    XML_Document_Node* n = (XML_Document_Node*)node;
    Gff4::FlatRef* ref = (Gff4::FlatRef*)out;
    {
        std::wstring name(L"Name");
        void* text = &n->GetAttribute((const ECBase::ECString&)name, g_emptyString);
        ref->SetStringField(0x1770, text);
    }
    {
        std::wstring name(L"MaterialObject");
        void* text = &n->GetAttribute((const ECBase::ECString&)name, g_emptyString);
        ref->SetStringField(0x1771, text);
    }
}

}
