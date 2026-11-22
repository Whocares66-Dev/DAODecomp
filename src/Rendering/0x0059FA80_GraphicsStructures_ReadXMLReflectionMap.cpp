#include <windows.h>
#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

extern int g_emptyString;

class GraphicsStructures {
public:
    static void __stdcall ReadXMLReflectionMap(void* node, void* out);
};

// FUNCTION: 0x0059FA80
void __stdcall GraphicsStructures::ReadXMLReflectionMap(void* node, void* out)
{
    std::wstring resName((const wchar_t*)"ResName");
    void* text = &((XML_Document_Node*)node)->GetAttribute((const ECBase::ECString&)resName, (ECBase::ECString&)g_emptyString);
    ((Gff4::FlatRef*)out)->SetStringField(0xc20, text);
}

