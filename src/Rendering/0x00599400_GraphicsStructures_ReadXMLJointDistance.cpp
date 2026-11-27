#include "XML_Document_Node.h"
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"

extern ECBase::ECString g_emptyString;

class String : public ECBase::ECString {
  // Preserve VC8 buffer classification and /GS stack placement without adding
  // storage.
  wchar_t gsBuffer[0];

public:
  String() {}
  using ECBase::ECString::operator=;
  String(const wchar_t *s) : ECBase::ECString(s) {}
  int WideToLong();
  float WideToFloat();
};

__declspec(align(16)) struct Vector4 {
  union {
    struct {
      float x, y, z, w;
    };
    __m128 simd;
  };
  Vector4() {}
  Vector4(float a, float b, float c) : x(a), y(b), z(c) {}
};

class Vector3 {
public:
  static inline Vector4 &Zero() {
    static Vector4 s_vector(0.0f, 0.0f, 0.0f);
    return s_vector;
  }
};

class GraphicsStructures {
public:
  void ReadXMLJointDistance(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef);
  void ParseVector3Text(const ECBase::ECString &text, float *out);
};

// FUNCTION: 0x00599400
void GraphicsStructures::ReadXMLJointDistance(XML_Document_Node *xmlNode,
                                              Gff4::FlatRef *flatRef) {
  Gff4::FlatRef *flat = (Gff4::FlatRef *)flatRef;
  float maxD;
  unsigned int flags;
  float minD;
  Vector4 vec;
  String text;
  text = ((XML_Document_Node *)xmlNode)
             ->GetAttribute((const ECBase::ECString &)String(L"Spring"),
                            g_emptyString);
  vec.x = 0.0f;
  vec.y = 0.0f;
  vec.z = 0.0f;
  if (text.length() == 0) {
    vec.simd = Vector3::Zero().simd;
  } else {
    ParseVector3Text(text, &vec.x);
  }
  text = ((XML_Document_Node *)xmlNode)
             ->GetAttribute((const ECBase::ECString &)String(L"MinDistance"),
                            g_emptyString);
  if (text.length() == 0) {
    minD = 0.0f;
  } else {
    minD = ((ECBase::ECString *)&text)->WideToFloat();
  }
  text = ((XML_Document_Node *)xmlNode)
             ->GetAttribute((const ECBase::ECString &)String(L"MaxDistance"),
                            g_emptyString);
  if (text.length() == 0) {
    maxD = 0.0f;
  } else {
    maxD = ((ECBase::ECString *)&text)->WideToFloat();
  }
  text = ((XML_Document_Node *)xmlNode)
             ->GetAttribute((const ECBase::ECString &)String(L"DistanceFlags"),
                            g_emptyString);
  if (text.length() == 0) {
    flags = 0;
  } else {
    flags = ((ECBase::ECString *)&text)->WideToLong();
  }
  {
    int view[7];
    flat->SetFloatField(((Gff4::TemplateView *)flat->GetTemplateView(view))
                            ->FindFieldById(0x17de),
                        &minD);
    flat->SetFloatField(((Gff4::TemplateView *)flat->GetTemplateView(view))
                            ->FindFieldById(0x17df),
                        &maxD);
    flat->SetVector4Field(((Gff4::TemplateView *)flat->GetTemplateView(view))
                              ->FindFieldById(0x17e0),
                          &vec.x);
    flat->SetDwordField(((Gff4::TemplateView *)flat->GetTemplateView(view))
                            ->FindFieldById(0x17e1),
                        &flags);
  }
}
