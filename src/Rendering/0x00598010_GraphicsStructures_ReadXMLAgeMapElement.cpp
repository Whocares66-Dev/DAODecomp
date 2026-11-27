#include "XML_Document_Node.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/FlatRef.h"      // verified class header (tools/adopt.py)

extern ECBase::ECString g_emptyString;

class GraphicsStructures {
public:
  void ParseVector3Text(ECBase::ECString *text, float *out);
  void ReadXMLAgeMapElement(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);
};

struct __declspec(align(16)) Vec4f {
  float v[4];
};

struct Color4 {
  float v[4];
  __forceinline Color4(float r, float g, float b, float a) {
    v[0] = r;
    v[1] = g;
    v[2] = b;
    v[3] = a;
  }
};

// FUNCTION: 0x00598010
void GraphicsStructures::ReadXMLAgeMapElement(XML_Document_Node *xmlNode,
                                              Gff4::FlatRef *flatRef) {
  Vec4f colorBox;
  float *color = colorBox.v;
  color[0] = 0.0;
  color[1] = 0.0;
  color[2] = 0.0;
  {
    ParseVector3Text(&xmlNode->GetAttribute(L"Color", g_emptyString), color);
  }
  Color4 copy(
      color[0], color[1], color[2],
      ((ECBase::ECString *)&xmlNode->GetAttribute(L"Alpha", g_emptyString))
          ->WideToFloat());
  {
    int tmp[4];
    float f;
    flatRef->SetFloatField(((Gff4::TemplateView *)flatRef->GetTemplateView(tmp))
                               ->FindFieldById(0x1798),
                           &(f = ((ECBase::ECString *)&xmlNode->GetAttribute(
                                      L"PercentLifeElapsed", g_emptyString))
                                     ->WideToFloat()));
  }
  {
    int tmp[4];
    float f;
    flatRef->SetFloatField(((Gff4::TemplateView *)flatRef->GetTemplateView(tmp))
                               ->FindFieldById(0x1799),
                           &(f = ((ECBase::ECString *)&xmlNode->GetAttribute(
                                      L"XScale", g_emptyString))
                                     ->WideToFloat()));
  }
  {
    int tmp[4];
    float f;
    flatRef->SetFloatField(((Gff4::TemplateView *)flatRef->GetTemplateView(tmp))
                               ->FindFieldById(0x179a),
                           &(f = ((ECBase::ECString *)&xmlNode->GetAttribute(
                                      L"YScale", g_emptyString))
                                     ->WideToFloat()));
  }
  {
    int tmp[4];
    flatRef->SetDword4Field(
        ((Gff4::TemplateView *)flatRef->GetTemplateView(tmp))
            ->FindFieldById(0x179b),
        (unsigned int *)copy.v);
  }
}
