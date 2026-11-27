#include "XML_Document_Node.h"
#include "ECBase/ECString.h"
extern const wchar_t DAT_00af029c[];

class GraphicsStructures {
public:
  int pad0[0x6c / 4];
  int unk6C[12];
  char unk9C;
  unsigned char flag9D;

  void ParseIntListText(void *text, void *intVector);
  void ReadXMLIndexData(void *xmlNode, void *flatRef);
};

// FUNCTION: 0x00597220
void GraphicsStructures::ReadXMLIndexData(void *xmlNode, void *flatRef) {
  typedef ECBase::ECString (XML_Document_Node::*GetTextValue)();
  GetTextValue getText =
      reinterpret_cast<GetTextValue>(&XML_Document_Node::GetText);
  ECBase::ECString trimmed =
      ((ECBase::ECString &)(static_cast<XML_Document_Node *>(xmlNode)
                                ->*getText)())
          .Trim(DAT_00af029c);
  ParseIntListText(&trimmed, unk6C);
  flag9D = 1;
}
