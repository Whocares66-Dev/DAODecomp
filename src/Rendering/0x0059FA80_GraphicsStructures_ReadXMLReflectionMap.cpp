#include <windows.h>
#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
void __stdcall ReadXMLReflectionMap(void* node, void* out);
}

// FUNCTION: 0x0059FA80
void __stdcall GraphicsStructures::ReadXMLReflectionMap(void* node, void* out)
{
    ((Gff4::FlatRef*)out)->SetStringField(0xc20, &((XML_Document_Node*)node)->GetAttribute("ResName", g_emptyString));
}
