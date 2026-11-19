#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    int pad[7];
};
}

extern int g_emptyString;

class XML_Document_Node {
public:
    void* GetAttribute(const void* name, void* defaultValue);
};

namespace Gff4 {
class FlatRef {
public:
    void SetStringField(unsigned int fieldId, void* text);
};
}

class GraphicsStructures {
public:
    static void __stdcall ReadXMLReflectionMap(void* node, void* out);
};

// FUNCTION: 0x0059FA80
void __stdcall GraphicsStructures::ReadXMLReflectionMap(void* node, void* out)
{
    std::wstring resName("ResName");
    void* text = ((XML_Document_Node*)node)->GetAttribute(&resName, &g_emptyString);
    ((Gff4::FlatRef*)out)->SetStringField(0xc20, text);
}
