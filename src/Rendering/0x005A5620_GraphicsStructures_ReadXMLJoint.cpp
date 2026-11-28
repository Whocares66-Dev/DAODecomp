#include <xmmintrin.h>
// The XML header supplies the binary interface for wide strings.
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "XML_Document_Node.h"
class String : public ECBase::ECString
{
  public:
    String(const wchar_t *s) : ECBase::ECString(s)
    {
    }
    operator const ECBase::ECString &() const
    {
        return reinterpret_cast<const ECBase::ECString &>(*this);
    }
    int WideToLong();
    float WideToFloat();
};
extern ECBase::ECString g_emptyString;
extern float g_jointLimitInfinity;
static __forceinline void SetByteFieldById(Gff4::FlatRef *ref, unsigned id, const unsigned char &value)
{
    int view[4];
    ref->SetByteField(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(id), &value);
}
struct __declspec(align(16)) Vector3
{
    union {
        struct
        {
            float x, y, z, w;
        };
        __m128 simd;
    };
    Vector3()
    {
    }
    Vector3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    static const Vector3 &UnitX()
    {
        static Vector3 s_vector(1.0f, 0.0f, 0.0f);
        return s_vector;
    }
    static const Vector3 &UnitZ()
    {
        static Vector3 s_vector(0.0f, 0.0f, 1.0f);
        return s_vector;
    }
    static const Vector3 &Zero()
    {
        static Vector3 s_vector(0.0f, 0.0f, 0.0f);
        return s_vector;
    }
};
class GraphicsStructures
{
  public:
    char pad[0x314];
    unsigned unk314[10];
    void ReadXMLJoint(XML_Document_Node *, Gff4::FlatRef *);
    void ParseVector3Text(const ECBase::ECString &, float *);
    int ParseJointType(void *);
    void ReadXMLJointD6(XML_Document_Node *, Gff4::FlatRef *);
    void ReadXMLJointDistance(XML_Document_Node *, Gff4::FlatRef *);
    void ReadXMLJointPulley(XML_Document_Node *, Gff4::FlatRef *);
    void ReadXMLJointRevolute(XML_Document_Node *, Gff4::FlatRef *);
    void ReadXMLJointSpherical(XML_Document_Node *, Gff4::FlatRef *);
};
struct ConstructText
{
};
inline void *operator new(size_t, void *buffer, ConstructText)
{
    return buffer;
}
class JointText
{
    __declspec(align(4)) wchar_t buffer[sizeof(ECBase::ECString) / sizeof(wchar_t)];

  public:
    __forceinline JointText()
    {
        ::new (buffer, ConstructText()) ECBase::ECString;
    }
    __forceinline ~JointText()
    {
        value().~ECString();
    }
    __forceinline ECBase::ECString &value()
    {
        return *reinterpret_cast<ECBase::ECString *>(buffer);
    }
};
// FUNCTION: 0x005A5620
void GraphicsStructures::ReadXMLJoint(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    struct
    {
        unsigned char pad0, pad1, pad2, enabled;
        XML_Document_Node *node;
        float torque, force;
        unsigned type, value;
    } values;
    values.node = node;
    float &force = values.force;
    float &torque = values.torque;
    unsigned &type = values.type;
    JointText storage;
    ECBase::ECString &text = storage.value();
    struct
    {
        Vector3 n1, a1, n2, a2, p2, p1;
    } vectors;
    Vector3 &n1 = vectors.n1;
    Vector3 &a1 = vectors.a1;
    Vector3 &n2 = vectors.n2;
    Vector3 &a2 = vectors.a2;
    Vector3 &p2 = vectors.p2;
    Vector3 &p1 = vectors.p1;
    text = node->GetAttribute(String(L"LocalNormal1"), g_emptyString);
    n1.x = 0.0f;
    n1.y = 0.0f;
    n1.z = 0.0f;
    if (!text.length())
        n1.simd = Vector3::UnitX().simd;
    else
        ParseVector3Text(text, &n1.x);
    text = node->GetAttribute(String(L"LocalNormal2"), g_emptyString);
    n2.x = 0.0f;
    n2.y = 0.0f;
    n2.z = 0.0f;
    if (!text.length())
        n2.simd = Vector3::UnitX().simd;
    else
        ParseVector3Text(text, &n2.x);
    text = node->GetAttribute(String(L"LocalAnchor1"), g_emptyString);
    p1.x = 0.0f;
    p1.y = 0.0f;
    p1.z = 0.0f;
    if (!text.length())
        p1.simd = Vector3::Zero().simd;
    else
        ParseVector3Text(text, &p1.x);
    text = node->GetAttribute(String(L"LocalAnchor2"), g_emptyString);
    p2.x = 0.0f;
    p2.y = 0.0f;
    p2.z = 0.0f;
    if (!text.length())
        p2.simd = Vector3::Zero().simd;
    else
        ParseVector3Text(text, &p2.x);
    text = node->GetAttribute(String(L"LocalAxis1"), g_emptyString);
    a1.x = 0.0f;
    a1.y = 0.0f;
    a1.z = 0.0f;
    if (!text.length())
        a1.simd = Vector3::UnitZ().simd;
    else
        ParseVector3Text(text, &a1.x);
    text = node->GetAttribute(String(L"LocalAxis2"), g_emptyString);
    a2.x = 0.0f;
    a2.y = 0.0f;
    a2.z = 0.0f;
    if (!text.length())
        a2.simd = Vector3::UnitZ().simd;
    else
        ParseVector3Text(text, &a2.x);
    text = node->GetAttribute(String(L"MaxForce"), g_emptyString);
    if (!text.length())
        force = g_jointLimitInfinity;
    else
        force = ((ECBase::ECString *)&text)->WideToFloat();
    text = node->GetAttribute(String(L"MaxTorque"), g_emptyString);
    if (!text.length())
        torque = g_jointLimitInfinity;
    else
        torque = ((ECBase::ECString *)&text)->WideToFloat();
    type = ParseJointType(&node->GetAttribute(String(L"Type"), g_emptyString));
    ref->SetStringField(0x17be, &node->GetAttribute(String(L"Target"), g_emptyString));
    {
        int view[4];
        unsigned &value = values.value;
        value = type;
        ref->SetDwordField(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17bf), &value);
        ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17c1), &n1.x);
        ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17c2), &n2.x);
        ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17c3), &p1.x);
        ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17c4), &p2.x);
        ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17c5), &a1.x);
        ref->SetVector4Field(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17c6), &a2.x);
        ref->SetFloatField(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17c7), &force);
        ref->SetFloatField(((Gff4::TemplateView *)ref->GetTemplateView(view))->FindFieldById(0x17c8), &torque);
    }
    SetByteFieldById(
        ref, 0x17c9,
        (values.enabled =
             ((ECBase::ECString *)&node->GetAttribute(String(L"CollisionEnabled"), g_emptyString))->WideToLong() != 0));
    Gff4::FlatFile *file = ref->file;
    switch (type)
    {
    case 0: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[0], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 1: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[1], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointD6(values.node, &child);
        break;
    }
    case 2: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[2], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointDistance(values.node, &child);
        break;
    }
    case 3: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[3], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 4: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[4], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 5: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[5], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 6: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[6], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 7: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[7], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointPulley(values.node, &child);
        break;
    }
    case 8: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[8], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointRevolute(values.node, &child);
        break;
    }
    case 9: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(unk314[9], 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointSpherical(values.node, &child);
        break;
    }
    }
}
