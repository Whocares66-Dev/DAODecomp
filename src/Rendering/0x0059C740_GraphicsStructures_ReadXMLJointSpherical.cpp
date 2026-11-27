#include <new>
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include "WideStringStream.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FlatRef.h"
#include "XML_Document_Node.h"
// Retain a character buffer so MSVC applies the legacy stack protection.
// All string operations use the XML header's string declaration.
class String {
public:
  wchar_t buf[8];
  int pad;
  unsigned length;
  int capacity;
  String() { new (((ECBase::ECString *)this)) ECBase::ECString(); }
  String(const wchar_t *s) {
    new (((ECBase::ECString *)this)) ECBase::ECString(s);
  }
  ~String() { ((ECBase::ECString *)this)->~ECString(); }
  void operator=(const ECBase::ECString &s) {
    ((ECBase::ECString *)this)->operator=(s);
  }
  operator const ECBase::ECString &() const {
    return *(const ECBase::ECString *)this;
  }
};
extern ECBase::ECString g_emptyString;
extern float g_jointLimitInfinity;
struct __declspec(align(16)) Vector3 {
  union {
    struct {
      float x, y, z, w;
    };
    __m128 simd;
  };
  Vector3() {}
  Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
  Vector3(const Vector3 &v) : x(v.x), y(v.y), z(v.z) {}
  static const Vector3 &UnitZ() {
    static Vector3 s_vector(0.0f, 0.0f, 1.0f);
    return s_vector;
  }
  static const Vector3 &Zero() {
    static Vector3 s_vector(0.0f, 0.0f, 0.0f);
    return s_vector;
  }
};
class GraphicsStructures {
public:
  void ReadXMLJointSpherical(XML_Document_Node *, Gff4::FlatRef *);
  void ReadVector3FromStream(void *, float *);
  void ReadFloatFromStream(void *, float *);
  void ReadByteFromStream(void *, unsigned char *);
  void ParseVector3Text(const ECBase::ECString &, float *);
};
// FUNCTION: 0x0059C740
void GraphicsStructures::ReadXMLJointSpherical(XML_Document_Node *node,
                                               Gff4::FlatRef *ref) {
  String text;
  struct {
    Vector3 swingSpring, swingAxis, jointSpring, swingLimit, twistSpring;
  } vectors;
  Vector3 &jointSpring = vectors.jointSpring, &swingAxis = vectors.swingAxis,
          &swingLimit = vectors.swingLimit, &swingSpring = vectors.swingSpring,
          &twistSpring = vectors.twistSpring;
  union {
    float distance;
    unsigned modeValue;
  };
  text = node->GetAttribute(L"JointSpring", g_emptyString);
  jointSpring.x = 0;
  jointSpring.y = 0;
  jointSpring.z = 0;
  if (!text.length)
    jointSpring.simd = Vector3::Zero().simd;
  else
    ParseVector3Text(text, &jointSpring.x);
  text = node->GetAttribute(L"ProjectionDistance", g_emptyString);
  if (!text.length)
    distance = 1.0f;
  else
    distance = ((ECBase::ECString *)&text)->WideToFloat();
  text = node->GetAttribute(L"SwingAxis", g_emptyString);
  swingAxis.x = 0;
  swingAxis.y = 0;
  swingAxis.z = 0;
  if (!text.length)
    swingAxis.simd = Vector3::UnitZ().simd;
  else
    ParseVector3Text(text, &swingAxis.x);
  text = node->GetAttribute(L"SwingLimit", g_emptyString);
  swingLimit.x = 0;
  swingLimit.y = 0;
  swingLimit.z = 0;
  if (!text.length)
    swingLimit.simd = Vector3::UnitZ().simd;
  else
    ParseVector3Text(text, &swingLimit.x);
  text = node->GetAttribute(L"SwingSpring", g_emptyString);
  swingSpring.x = 0;
  swingSpring.y = 0;
  swingSpring.z = 0;
  if (!text.length)
    swingSpring.simd = Vector3::Zero().simd;
  else
    ParseVector3Text(text, &swingSpring.x);
  text = node->GetAttribute(L"TwistSpring", g_emptyString);
  twistSpring.x = 0;
  twistSpring.y = 0;
  twistSpring.z = 0;
  if (!text.length)
    twistSpring.simd = Vector3::Zero().simd;
  else
    ParseVector3Text(text, &twistSpring.x);
  WideStringStream stream;
  struct {
    Vector3 a, b;
  } limits;
  Vector3 &a = limits.a;
  Vector3 &b = limits.b;
  a.Vector3::Vector3(Vector3::UnitZ());
  b.Vector3::Vector3(Vector3::UnitZ());
  stream.ResetWideStringStream(
      node->GetAttribute(L"TwistLimit", g_emptyString));
  ReadVector3FromStream(&stream, &a.x);
  ReadVector3FromStream(&stream, &b.x);
  unsigned mode = 0;
  int m = ((ECBase::ECString *)&node->GetAttribute(L"PROJECTIONMODE",
                                                   g_emptyString))
              ->WideToLong();
  switch (m) {
  case 0:
    mode = 0;
    break;
  case 1:
    mode = 1;
    break;
  }
  unsigned flags = 0;
  int bits =
      ((ECBase::ECString *)&node->GetAttribute(L"SphereFlags", g_emptyString))
          ->WideToLong();
  if (bits & 1)
    flags = 1;
  if (bits & 2)
    flags |= 2;
  if (bits & 4)
    flags |= 4;
  if (bits & 8)
    flags |= 8;
  if (bits & 16)
    flags |= 16;
  {
    Gff4::TemplateView view;
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                             ->FindFieldById(0x17ca),
                         &swingAxis.x);
    ref->SetFloatField(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                           ->FindFieldById(0x17cb),
                       &distance);
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                             ->FindFieldById(0x17cc),
                         &a.x);
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                             ->FindFieldById(0x17cd),
                         &b.x);
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                             ->FindFieldById(0x17ce),
                         &swingLimit.x);
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                             ->FindFieldById(0x17cf),
                         &twistSpring.x);
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                             ->FindFieldById(0x17d0),
                         &swingSpring.x);
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                             ->FindFieldById(0x17d1),
                         &jointSpring.x);
    modeValue = mode;
    ref->SetDwordField(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                           ->FindFieldById(0x17d2),
                       &modeValue);
    ref->SetDwordField(((Gff4::TemplateView *)ref->GetTemplateView(&view))
                           ->FindFieldById(0x17d3),
                       &flags);
  }
}
