#define std ECStringStd
#include "ECBase/ECString.h"
#include <vector>
#undef std
namespace std {
using ECStringStd::vector;
using ECStringStd::pair;
}
#define ECBase XMLNodeECBase
#include "XML_Document_Node.h"
#undef ECBase

extern wchar_t DAT_00af029c[];

class GraphicsStructures {
public:
    void ParseIntListText(void* text, void* intVector);
    void ReadXMLVertexFlags(void* xmlNode, void* flatRef);
};

struct NodeText {
    char storage[sizeof(XMLNodeECBase::ECString)];
    __forceinline NodeText(XML_Document_Node* node, XMLNodeECBase::ECString*& result) { result = (XMLNodeECBase::ECString*)node->GetText(storage); }
    __forceinline ~NodeText() { ((XMLNodeECBase::ECString*)storage)->~ECString(); }
    __forceinline XMLNodeECBase::ECString& value(XMLNodeECBase::ECString*& result) { return *result; }
};

#pragma strict_gs_check(on)
// FUNCTION: 0x00598BD0
void GraphicsStructures::ReadXMLVertexFlags(void* xmlNode, void* flatRef)
{
    XMLNodeECBase::ECString* result;
    std::wstring text;
    text = NodeText((XML_Document_Node*)xmlNode, result).value(result).Trim(DAT_00af029c);
    if (text.length > 0) {
        this->ParseIntListText(&text, (char*)this + 0x8c);
    }
}


