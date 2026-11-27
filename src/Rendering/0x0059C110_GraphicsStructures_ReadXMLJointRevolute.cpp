#include <xmmintrin.h>
#include "ECBase/ECString.h"
#include "WideStringStream.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FlatRef.h"
// Only the attribute interface is needed here; the shared XML header still
// declares the legacy string stand-in.
class XML_Document_Node {
public:
  ECBase::ECString &GetAttribute(const ECBase::ECString &, ECBase::ECString &);
};
class String : public ECBase::ECString {
  wchar_t gs[0];

public:
  String(const wchar_t *s) : ECBase::ECString(s) {}
  int WideToLong();
  float WideToFloat();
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
  void ReadXMLJointRevolute(XML_Document_Node *, Gff4::FlatRef *);
  void ReadVector3FromStream(void *, float *);
  void ReadFloatFromStream(void *, float *);
  void ReadByteFromStream(void *, unsigned char *);
  void ParseVector3Text(const ECBase::ECString &, float *);
};
// FUNCTION: 0x0059C110
void GraphicsStructures::ReadXMLJointRevolute(XML_Document_Node *node,
                                              Gff4::FlatRef *ref) {
  struct Text : ECBase::ECString {
    wchar_t gs[0];
    using ECBase::ECString::operator=;
  } text;
  unsigned flags = 0;
  {
    int bits = ((ECBase::ECString *)&node->GetAttribute(
                    String(L"RevoluteFlags"), g_emptyString))
                   ->WideToLong();
    if (bits & 1)
      flags = 1;
    if (bits & 2)
      flags |= 2;
    if (bits & 4)
      flags |= 4;
  }
  WideStringStream stream;
  struct {
    Vector3 b, a;
  } limits;
  Vector3 &a = limits.a;
  Vector3 &b = limits.b;
  a.Vector3::Vector3(Vector3::UnitZ());
  b.Vector3::Vector3(Vector3::UnitZ());
  stream.ResetWideStringStream(
      node->GetAttribute(String(L"Limit"), g_emptyString));
  ReadVector3FromStream(&stream, &a.x);
  ReadVector3FromStream(&stream, &b.x);
  struct {
    float velocity, distance, force;
  } values;
  float &velocity = values.velocity;
  float &distance = values.distance;
  float &force = values.force;
  force = g_jointLimitInfinity;
  velocity = 0;
  unsigned char freeSpin = 0;
  stream.ResetWideStringStream(
      node->GetAttribute(String(L"Motor"), g_emptyString));
  ReadFloatFromStream(&stream, &force);
  ReadFloatFromStream(&stream, &velocity);
  ReadByteFromStream(&stream, &freeSpin);
  Vector3 spring;
  unsigned mode;
  {
    float angle;
    text = node->GetAttribute(String(L"ProjectionAngle"), g_emptyString);
    if (!text.size())
      angle = 0.08726640045642853f;
    else
      angle = ((ECBase::ECString *)&text)->WideToFloat();
    text = node->GetAttribute(String(L"ProjectionDistance"), g_emptyString);
    if (!text.size())
      distance = 1.0f;
    else
      distance = ((ECBase::ECString *)&text)->WideToFloat();
    text = node->GetAttribute(String(L"Spring"), g_emptyString);
    spring.x = 0.0f;
    spring.y = 0.0f;
    spring.z = 0.0f;
    if (!text.size())
      spring.simd = Vector3::Zero().simd;
    else
      ParseVector3Text(text, &spring.x);
    mode = 0;
    int m = ((ECBase::ECString *)&node->GetAttribute(String(L"PROJECTIONMODE"),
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
    {
      int view[7];
      ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))
                               ->FindFieldById(0x17d4),
                           &a.x);
      ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))
                               ->FindFieldById(0x17d5),
                           &b.x);
      ref->SetFloatField(((Gff4::TemplateView *)ref->GetTemplateView(view))
                             ->FindFieldById(0x17d6),
                         &distance);
      ref->SetFloatField(((Gff4::TemplateView *)ref->GetTemplateView(view))
                             ->FindFieldById(0x17d7),
                         &angle);
    }
  }
  {
    int view[7];
    unsigned modeValue = mode;
    ref->SetDwordField(((Gff4::TemplateView *)ref->GetTemplateView(view))
                           ->FindFieldById(0x17d8),
                       &modeValue);
    ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))
                             ->FindFieldById(0x17d9),
                         &spring.x);
    ref->SetFloatField(((Gff4::TemplateView *)ref->GetTemplateView(view))
                           ->FindFieldById(0x17da),
                       &force);
    ref->SetFloatField(((Gff4::TemplateView *)ref->GetTemplateView(view))
                           ->FindFieldById(0x17db),
                       &velocity);
    unsigned char boolean = freeSpin != 0;
    ref->SetByteField(((Gff4::TemplateView *)ref->GetTemplateView(view))
                          ->FindFieldById(0x17dc),
                      &boolean);
    ref->SetDwordField(((Gff4::TemplateView *)ref->GetTemplateView(view))
                           ->FindFieldById(0x17dd),
                       &flags);
  }
}
