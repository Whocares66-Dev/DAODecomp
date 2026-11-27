// Candidate for 0x0059FB00 GraphicsStructures::ReadXMLIrradianceMap.
// Keep the XML header's auxiliary string separate from the shared string
// declaration, which also supplies the narrow-text constructor used here.
#include <vector>
#include <utility>
#include <string.h>
#include "XMLParser3000/XMLNodeBuilder.h"
namespace XMLDocumentHeaderStd {
using std::pair;
using std::vector;
} // namespace XMLDocumentHeaderStd
#include "XML_Document_Node.h"
#include "StdWString.h"
#include "Gff4/TemplateView.h"
// FlatRef's auxiliary view declaration overlaps the complete view header.
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

__declspec(align(16)) struct Matrix4Buffer {
  float m[16];
};

class GraphicsStructures {
public:
  void ParseMatrix4Text(ECBase::ECString *text, float *out);
  void ReadXMLIrradianceMap(XML_Document_Node *node, Gff4::FlatRef *out);
};

// The original reads each matrix through an inline helper taking both strings
// as const ECString&: the literals become implicit-conversion temporaries,
// built right to left (the default first, as in the exe).
static __forceinline ECBase::ECString &Attribute(XML_Document_Node *n,
                                                 const ECBase::ECString &name,
                                                 const ECBase::ECString &def) {
  return n->GetAttribute(name, const_cast<ECBase::ECString &>(def));
}

// FUNCTION: 0x0059FB00
void GraphicsStructures::ReadXMLIrradianceMap(XML_Document_Node *node,
                                              Gff4::FlatRef *out) {
  Matrix4Buffer mtx;
  {
    out->SetStringField(0x186d, &node->GetAttribute("ResName", g_emptyString));
  }
  {
    ParseMatrix4Text(
        &Attribute(node, L"MatrixRed", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"),
        mtx.m);
  }
  {
    Gff4::TemplateView view;
    out->SetFloat16Field(
        (unsigned int)((Gff4::TemplateView *)out->GetTemplateView(&view))
            ->FindFieldById(0x18c0),
        mtx.m);
  }
  {
    ParseMatrix4Text(
        &Attribute(node, L"MatrixGreen", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"),
        mtx.m);
  }
  {
    Gff4::TemplateView view;
    out->SetFloat16Field(
        (unsigned int)((Gff4::TemplateView *)out->GetTemplateView(&view))
            ->FindFieldById(0x18c1),
        mtx.m);
  }
  {
    ParseMatrix4Text(
        &Attribute(node, L"MatrixBlue", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"),
        mtx.m);
  }
  {
    Gff4::TemplateView view;
    out->SetFloat16Field(
        (unsigned int)((Gff4::TemplateView *)out->GetTemplateView(&view))
            ->FindFieldById(0x18c2),
        mtx.m);
  }
}
