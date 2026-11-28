#include "ECBase/ECString.h"
#include "XML_Document_Node.h"

extern const wchar_t DAT_00af029c[];

class GraphicsStructures
{
  public:
    int pad[31];
    void ParseFloatListText(void *text, void *floatVector);
    void ReadXMLVertexMasses(void *xmlNode, void *flatRef);
};

// FUNCTION: 0x00598AF0
void GraphicsStructures::ReadXMLVertexMasses(void *xmlNode, void *flatRef)
{
    ECBase::ECString text;
    text = ((XML_Document_Node *)xmlNode)->GetText().Trim(DAT_00af029c);
    if (text.length() > 0)
    {
        ParseFloatListText(&text, (char *)this + 0x7c);
    }
}
