#include "ECBase/ECString.h"
#include "XML_Document_Node.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

class String : public ECBase::ECString {
public:
  __forceinline String(const wchar_t *text) : ECBase::ECString(text) {}
  int WideToLong();
};

struct TemplateViewTemporary {
  Gff4::TemplateView view;
  __forceinline TemplateViewTemporary() {}
};

__forceinline void
SetDwordField(Gff4::FlatRef *ref, unsigned fieldId, unsigned value,
              const TemplateViewTemporary &temp = TemplateViewTemporary()) {
  ref->SetDwordField(((Gff4::TemplateView *)ref->GetTemplateView((void *)&temp))
                         ->FindFieldById(fieldId),
                     &value);
}

__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value) {
  if (field)
    *static_cast<unsigned char *>(GetFieldPtr(field)) = *value;
}

__forceinline void
SetByteField(Gff4::FlatRef *ref, unsigned fieldId, unsigned char value,
             const TemplateViewTemporary &temp = TemplateViewTemporary()) {
  ref->SetByteField(((Gff4::TemplateView *)ref->GetTemplateView((void *)&temp))
                        ->FindFieldById(fieldId),
                    &value);
}

class GraphicsStructures {
public:
  int ParseEmitterAttachmentType(const ECBase::ECString &name);
  void ReadXMLEmitterAttachment(XML_Document_Node *node, Gff4::FlatRef *out);
};

// FUNCTION: 0x005A2190
void GraphicsStructures::ReadXMLEmitterAttachment(XML_Document_Node *node,
                                                  Gff4::FlatRef *out) {
  SetDwordField(out, 0x1866,
                ParseEmitterAttachmentType(node->GetAttribute(
                    (const ECBase::ECString &)String(L"Type"),
                    (ECBase::ECString &)g_emptyString)));
  out->SetStringField(
      0x1867, &node->GetAttribute((const ECBase::ECString &)String(L"Name"),
                                  (ECBase::ECString &)g_emptyString));
  SetByteField(out, 0x18c6,
               ((ECBase::ECString *)&node->GetAttribute(
                    (const ECBase::ECString &)String(L"SpawnOnSurface"),
                    (ECBase::ECString &)g_emptyString))
                       ->WideToLong() != 0);
  SetByteField(out, 0x18c7,
               ((ECBase::ECString *)&node->GetAttribute(
                    (const ECBase::ECString &)String(L"UseNormalForVelocity"),
                    (ECBase::ECString &)g_emptyString))
                       ->WideToLong() != 0);
}
