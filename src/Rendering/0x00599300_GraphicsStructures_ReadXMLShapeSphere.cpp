#include "XML_Document_Node.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
// FlatRef also carries a legacy TemplateView declaration.
#include "Gff4/FlatRef.h" // verified class header (tools/adopt.py)

extern ECBase::ECString g_emptyString;

namespace Math {
float __cdecl SphereVolume(float radius);
}

class GraphicsStructures {
public:
  int pad0[0x2f];
  float volume;
  void ReadXMLShapeSphere(void *xmlNode, void *flatRef);
};

__forceinline void SetFloat(Gff4::FlatRef *ref, unsigned id, float v) {
  int view[4];
  ref->SetFloatField(
      ((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(id),
      &v);
}

// FUNCTION: 0x00599300
void GraphicsStructures::ReadXMLShapeSphere(void *xmlNode, void *flatRef) {
  XML_Document_Node *node = (XML_Document_Node *)xmlNode;
  SetFloat((Gff4::FlatRef *)flatRef, 0x17b8,
           ((ECBase::ECString *)&node->GetAttribute(L"Radius", g_emptyString))
               ->WideToFloat());
  volume = Math::SphereVolume(
      ((ECBase::ECString *)&node->GetAttribute(L"Radius", g_emptyString))
          ->WideToFloat());
}
