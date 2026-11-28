#include <windows.h>
#include "ECBase/ECString.h"
#include "XML_Document_Node.h" // verified class header (tools/adopt.py)

#include "Gff4/FlatRef.h"
extern ECBase::ECString g_emptyString;

class GraphicsStructures {
public:
  void ReadXMLNodeCrustHierarchy(void *node, void *out);
};

__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value) {
  if (field)
    *(unsigned char *)GetFieldPtr(field) = *value;
}

// FUNCTION: 0x005A2740
void GraphicsStructures::ReadXMLNodeCrustHierarchy(void *node, void *out) {
  Gff4::FlatRef *flat;
  XML_Document_Node *xml;
  {
    xml = (XML_Document_Node *)node;
    flat = (Gff4::FlatRef *)out;
    flat->SetStringField(6000, (&xml->GetAttribute(L"Name", g_emptyString)));
  }
  int tv[4];
  flat->SetByteField(
      ((Gff4::TemplateView *)flat->GetTemplateView(tv))->FindFieldById(0x185b),
      (unsigned char *)&(
          *(unsigned char *)&node =
              (unsigned char)((ECBase::ECString *)&xml->GetAttribute(
                                  L"HookID", g_emptyString))
                  ->WideToLong()));
}
