#include <windows.h>
#include "XML_Document_Node.h"
#include "Gff4/FlatRef.h"

// Preserve the attribute-name temporary through the complete field-write
// expression.
__forceinline const ECBase::ECString &
AttributeName(const ECBase::ECString &name) {
  return name;
}

extern ECBase::ECString g_emptyString;

// GetTemplateView writes the four-word view used by the field setters.
__forceinline void WriteDword(Gff4::FlatRef *out, unsigned id,
                              const unsigned int *value) {
  unsigned int key[4];
  out->SetDwordField(
      ((Gff4::TemplateView *)out->GetTemplateView(key))->FindFieldById(id),
      value);
}

__forceinline void WriteFloat(Gff4::FlatRef *out, unsigned id,
                              const float *value) {
  unsigned int key[4];
  out->SetFloatField(
      ((Gff4::TemplateView *)out->GetTemplateView(key))->FindFieldById(id),
      value);
}

__forceinline void WriteDword4(Gff4::FlatRef *out, unsigned id,
                               const float *value) {
  unsigned int key[4];
  out->SetDword4Field(
      ((Gff4::TemplateView *)out->GetTemplateView(key))->FindFieldById(id),
      reinterpret_cast<const unsigned int *>(value));
}

__forceinline void WriteByte(Gff4::FlatRef *out, unsigned id,
                             const unsigned char *value) {
  unsigned int key[4];
  out->SetByteField(
      ((Gff4::TemplateView *)out->GetTemplateView(key))->FindFieldById(id),
      value);
}

class GraphicsStructures {
public:
  void ParseVector3Text(const ECBase::ECString &text, float *out);
  void ReadXMLNodeLight(XML_Document_Node *node, Gff4::FlatRef *out, bool flag);
};

// FUNCTION: 0x0059F320
void GraphicsStructures::ReadXMLNodeLight(XML_Document_Node *node,
                                          Gff4::FlatRef *out, bool flag) {
  unsigned char b;
  {
    __declspec(align(16)) float colour[4];
    colour[0] = 0.0;
    colour[1] = 0.0;
    colour[2] = 0.0;
    {
      this->ParseVector3Text(node->GetAttribute(L"Color", g_emptyString),
                             colour);
    }
    float v[4];
    v[0] = colour[0];
    v[1] = colour[1];
    v[2] = colour[2];
    v[3] = 1.0f;
    {
      out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    }
    ECBase::ECString *idStr;
    {
      idStr = (ECBase::ECString *)&node->GetAttribute(L"ID", g_emptyString);
    }
    {
      if (idStr->size() != 0) {
        unsigned int id = idStr->WideToLongSigned();
        WriteDword(out, 0x1774, &id);
      }
    }
    WriteDword4(out, 0x1777, v);
  }
  {
    float f;
    WriteFloat(out, 0x1778,
               &(f = ((ECBase::ECString *)&node->GetAttribute(L"Radius",
                                                              g_emptyString))
                         ->WideToFloat()));
  }
  {
    float f;
    WriteFloat(out, 0x1869,
               &(f = ((ECBase::ECString *)&node->GetAttribute(
                          L"IntensityVariation", g_emptyString))
                         ->WideToFloat()));
  }
  {
    float f;
    WriteFloat(out, 0x186a,
               &(f = ((ECBase::ECString *)&node->GetAttribute(
                          L"IntensityPeriod", g_emptyString))
                         ->WideToFloat()));
  }
  {
    float f;
    WriteFloat(out, 0x186b,
               &(f = ((ECBase::ECString *)&node->GetAttribute(
                          L"IntensityPeriodDelta", g_emptyString))
                         ->WideToFloat()));
  }
  WriteByte(out, 0x1779,
            &(b = flag ? true
                       : ((ECBase::ECString *)&node->GetAttribute(
                              static_cast<const ECBase::ECString &>(
                                  AttributeName(L"IsStatic")),
                              g_emptyString))
                                 ->WideToLongSigned() != 0));
  {
    WriteByte(out, 0x1898,
              &(b = (unsigned char)((ECBase::ECString *)&node->GetAttribute(
                                        L"AffectsDomain", g_emptyString))
                        ->WideToLongSigned()));
  }
  {
    WriteByte(out, 0x18c4,
              &(b = ((ECBase::ECString *)&node->GetAttribute(
                         L"UseVariationTint", g_emptyString))
                        ->WideToLongSigned() != 0));
  }
  {
    WriteByte(out, 0x18c9,
              &(b = (unsigned char)((ECBase::ECString *)&node->GetAttribute(
                                        L"Version", g_emptyString))
                        ->WideToLongSigned()));
  }
  ECBase::ECString *occ;
  {
    occ = (ECBase::ECString *)&node->GetAttribute(L"CanBeOccluded",
                                                  g_emptyString);
  }
  if (occ->size() == 0) {
    b = 0;
    WriteByte(out, 0x18c3, &b);
  } else {
    b = occ->WideToLongSigned() != 0;
    WriteByte(out, 0x18c3, &b);
  }
}
