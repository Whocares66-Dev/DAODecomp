#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
void __stdcall ReadXMLNodeTerrain(void* node, void* out);
}

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
void __stdcall ReadXMLAttribute(void* node, void* out);
}

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
class GraphicsStructures {
public:
    void ReadXMLNamedNode(void* node, void* out);
};
}

// From src/Rendering/0x005A2360_GraphicsStructures_ReadXMLNodeTerrain.cpp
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

// From src/Rendering/0x005A24B0_GraphicsStructures_ReadXMLAttribute.cpp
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

// From src/Rendering/0x005A2830_GraphicsStructures_ReadXMLNamedNode.cpp
// FUNCTION: 0x005A2830
void GraphicsStructures::GraphicsStructures::ReadXMLNamedNode(void* node, void* out)
{
    XML_Document_Node* n = (XML_Document_Node*)node;
    Gff4::FlatRef* ref = (Gff4::FlatRef*)out;
    ref->SetStringField(6000, (&n->GetAttribute(L"Name", g_emptyString)));
}
