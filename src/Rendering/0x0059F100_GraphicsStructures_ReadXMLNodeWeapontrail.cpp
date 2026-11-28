#include "XML_Document_Node.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h" // verified class header (tools/adopt.py)

extern ECBase::ECString g_emptyString;

class GraphicsStructures {
public:
  void ReadXMLNodeWeapontrail(XML_Document_Node *node, Gff4::FlatRef *out);
};

void Gff4::FlatRef::SetFloatField(void *field, const float *value) {
  if (field)
    *(float *)GetFieldPtr(field) = *value;
}
__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value) {
  if (field)
    *(unsigned char *)GetFieldPtr(field) = *value;
}

// FUNCTION: 0x0059F100
void GraphicsStructures::ReadXMLNodeWeapontrail(XML_Document_Node *node,
                                                Gff4::FlatRef *out) {
  {
    ((Gff4::FlatRef *)out)
        ->SetStringField(
            6000,
            &((XML_Document_Node *)node)->GetAttribute(L"Name", g_emptyString));
  }
  {
    ((Gff4::FlatRef *)out)
        ->SetStringField(6001,
                         &((XML_Document_Node *)node)
                              ->GetAttribute(L"MaterialObject", g_emptyString));
  }
  {
    union {
      float v;
      bool b;
    } value;
    int tv[4];
    ((Gff4::FlatRef *)out)
        ->SetFloatField(
            ((Gff4::TemplateView *)((Gff4::FlatRef *)out)->GetTemplateView(tv))
                ->FindFieldById(0x1894),
            &(value.v = ((ECBase::ECString *)&((XML_Document_Node *)node)
                             ->GetAttribute(L"SegmentLength", g_emptyString))
                            ->WideToFloat()));
  }
  {
    union {
      float v;
      bool b;
    } value;
    int tv[4];
    ((Gff4::FlatRef *)out)
        ->SetFloatField(
            ((Gff4::TemplateView *)((Gff4::FlatRef *)out)->GetTemplateView(tv))
                ->FindFieldById(0x1895),
            &(value.v = ((ECBase::ECString *)&((XML_Document_Node *)node)
                             ->GetAttribute(L"Duration", g_emptyString))
                            ->WideToFloat()));
  }
  {
    union {
      float v;
      bool b;
    } value;
    int tv[4];
    ((Gff4::FlatRef *)out)
        ->SetByteField(
            ((Gff4::TemplateView *)((Gff4::FlatRef *)out)->GetTemplateView(tv))
                ->FindFieldById(0x18c4),
            (const unsigned char *)&(
                value.b =
                    ((ECBase::ECString *)&((XML_Document_Node *)node)
                         ->GetAttribute(L"UseVariationTint", g_emptyString))
                        ->WideToLongSigned() != 0));
  }
}
