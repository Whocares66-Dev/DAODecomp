#include "XML_Document_Node.h"
#include "ECBase/ECString.h"
extern const wchar_t DAT_00af029c[];

class GraphicsStructures {
public:
  int pad0[0x5c / 4];
  int unk5C[16];
  char unk9C;
  unsigned char flag9D;

  void ParseFloatListText(void *text, void *intVector);
  void ReadXMLVertexData(void *xmlNode, void *flatRef);
};

// FUNCTION: 0x00597170
void GraphicsStructures::ReadXMLVertexData(void *xmlNode, void *flatRef) {
  typedef ECBase::ECString (XML_Document_Node::*GetTextValue)();
  GetTextValue getText =
      reinterpret_cast<GetTextValue>(&XML_Document_Node::GetText);
  ECBase::ECString trimmed =
      ((ECBase::ECString &)(static_cast<XML_Document_Node *>(xmlNode)
                                ->*getText)())
          .Trim(DAT_00af029c);
  ParseFloatListText(&trimmed, unk5C);
  unk9C = 1;
}
