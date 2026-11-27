#include "XML_Document_Node.h" // verified class header (tools/adopt.py)
#include "Gff4/FlatRef.h"      // verified class header (tools/adopt.py)

class GraphicsStructures {
public:
  void ParseFloatText(const ECBase::ECString &text, float *out);
  void ReadXMLScale(void *xmlNode, void *flatRef);
};

// FUNCTION: 0x00598A50
void GraphicsStructures::ReadXMLScale(void *xmlNode, void *flatRef) {
  int view[4];
  XML_Document_Node *n = (XML_Document_Node *)xmlNode;
  // The header exposes the string return buffer as an explicit argument.
  typedef ECBase::ECString (XML_Document_Node::*GetTextValue)();
  ParseFloatText(
      (n->*reinterpret_cast<GetTextValue>(&XML_Document_Node::GetText))(),
      (float *)&xmlNode);
  ((Gff4::FlatRef *)flatRef)
      ->SetFloatField(((Gff4::TemplateView *)((Gff4::FlatRef *)flatRef)
                           ->GetTemplateView(view))
                          ->FindFieldById(0x1886),
                      (float *)&xmlNode);
}
