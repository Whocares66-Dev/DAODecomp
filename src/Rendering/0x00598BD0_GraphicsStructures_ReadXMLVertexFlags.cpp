#define std ECStringStd
#include "ECBase/ECString.h"
#include <vector>
#undef std
namespace std
{
using ECStringStd::pair;
using ECStringStd::vector;
} // namespace std
#include "XML_Document_Node.h"

extern wchar_t DAT_00af029c[];

class GraphicsStructures
{
  public:
    void ParseIntListText(void *text, void *intVector);
    void ReadXMLVertexFlags(void *xmlNode, void *flatRef);
};

struct NodeText
{
    char storage[sizeof(ECBase::ECString)];
    __forceinline NodeText(XML_Document_Node *node, ECBase::ECString *&result)
    {
        result = (ECBase::ECString *)node->GetText(storage);
    }
    __forceinline ~NodeText()
    {
        ((ECBase::ECString *)storage)->~ECString();
    }
    __forceinline ECBase::ECString &value(ECBase::ECString *&result)
    {
        return *result;
    }
};

// FUNCTION: 0x00598BD0
void GraphicsStructures::ReadXMLVertexFlags(void *xmlNode, void *flatRef)
{
    ECBase::ECString *result;
    ECBase::ECString text;
    text = NodeText((XML_Document_Node *)xmlNode, result).value(result).Trim(DAT_00af029c);
    if (text.length() > 0)
    {
        this->ParseIntListText(&text, (char *)this + 0x8c);
    }
}
