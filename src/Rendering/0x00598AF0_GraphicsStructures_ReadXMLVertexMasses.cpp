#define wstring ECWideString
#include "ECBase/ECString.h"
#undef wstring
// The XML header carries the out-of-line string ABI used by this caller.
#define ECBase XMLDocumentHeaderECBase
#include "XML_Document_Node.h"
#undef ECBase

extern int DAT_00af029c;

class GraphicsStructures {
public:
    int pad[31];
    void ParseFloatListText(void* text, void* floatVector);
    void ReadXMLVertexMasses(void* xmlNode, void* flatRef);
};

struct XMLTextLocal : std::wstring { wchar_t stackBuffer[0]; };

// FUNCTION: 0x00598AF0
void GraphicsStructures::ReadXMLVertexMasses(void* xmlNode, void* flatRef)
{
    typedef std::wstring (ECBase::ECString::*TrimABI)(void*);
    typedef std::wstring (XML_Document_Node::*GetTextABI)();
    XMLTextLocal text;
    (std::wstring&)text = (((ECBase::ECString*)&(((XML_Document_Node*)xmlNode)->*reinterpret_cast<GetTextABI>(&XML_Document_Node::GetText))())->*reinterpret_cast<TrimABI>(&ECBase::ECString::Trim))(&DAT_00af029c);
    if (text.length > 0) {
        ParseFloatListText(&text, (char*)this + 0x7c);
    }
}

