#include "GraphicsStructures/XMLToGff4Converter.h"
#include "XML_Document_Node.h"
#include "GraphicsStructures/VertexElement.h"
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "Gff4/TemplateView.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "WideStringStream.h"
#include <windows.h>

extern ECBase::ECString g_emptyString;
float g_jointLimitInfinity;

namespace GraphicsStructures
{
void __stdcall ReadXMLAgeMap(void *xmlNode, void *flatRef);
}

// FUNCTION: 0x00597F60
void __stdcall GraphicsStructures::ReadXMLAgeMap(void *xmlNode, void *flatRef)
{
    int tmp[4];
    Gff4::FlatRef *flat = (Gff4::FlatRef *)flatRef;
    // One full expression, as the original: the literal's temporary string lives
    // until SetDwordField has returned.
    flat->SetDwordField(((Gff4::TemplateView *)flat->GetTemplateView(tmp))->FindFieldById(0x1797),
                        (unsigned int *)&(xmlNode = (void *)((ECBase::ECString *)&((XML_Document_Node *)xmlNode)
                                                                 ->GetAttribute(L"Count", g_emptyString))
                                                        ->WideToLong()));
}

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{
void __stdcall ReadXMLReflectionMap(void *node, void *out);
}

// FUNCTION: 0x00598ED0
void GraphicsStructures::XMLToGff4Converter::WriteVertexDeclaratorElement(VertexElement *e, Gff4::FlatRef *ref)
{
    Gff4::TemplateView buf;
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5a), reinterpret_cast<unsigned int *>(&e->stream));
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5b), reinterpret_cast<unsigned int *>(&e->offset));
    unsigned int v = e->type;
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5c), &v);
    v = e->usage;
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5d), &v);
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5e),
                       reinterpret_cast<unsigned int *>(&e->usageIndex));
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(0x1f5f), reinterpret_cast<unsigned int *>(&e->method));
}

// FUNCTION: 0x0059FA80
void __stdcall GraphicsStructures::ReadXMLReflectionMap(void *node, void *out)
{
    ((Gff4::FlatRef *)out)->SetStringField(0xc20, &((XML_Document_Node *)node)->GetAttribute("ResName", g_emptyString));
}

// Candidate for 0x005A20C0 GraphicsStructures::ReadXMLNodeEmitterGroup.

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{

// FUNCTION: 0x005A20C0
void __stdcall ReadXMLNodeEmitterGroup(void *node, void *out)
{
    XML_Document_Node *n = (XML_Document_Node *)node;
    Gff4::FlatRef *ref = (Gff4::FlatRef *)out;
    {
        ref->SetStringField(0x1770, (&n->GetAttribute(L"Name", g_emptyString)));
    }
    {
        ref->SetStringField(0x1771, (&n->GetAttribute(L"MaterialObject", g_emptyString)));
    }
}

} // namespace GraphicsStructures

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{
void __stdcall ReadXMLNodeTerrain(void *node, void *out);
}

// FUNCTION: 0x005A2360
void __stdcall GraphicsStructures::ReadXMLNodeTerrain(void *node, void *out)
{
    XML_Document_Node *n = (XML_Document_Node *)node;
    Gff4::FlatRef *f = (Gff4::FlatRef *)out;
    {
        f->SetStringField(6000, &n->GetAttribute(L"Name", g_emptyString));
    }
    {
        f->SetStringField(0x1774, &n->GetAttribute(L"ID", g_emptyString));
    }
    {
        f->SetStringField(0x1771, &n->GetAttribute(L"MaterialObject", g_emptyString));
    }
    {
        f->SetStringField(0x1772, &n->GetAttribute(L"MaterialLibrary", g_emptyString));
    }
}

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{
void __stdcall ReadXMLAttribute(void *node, void *out);
}

// FUNCTION: 0x005A24B0
void __stdcall GraphicsStructures::ReadXMLAttribute(void *node, void *out)
{
    {
        ((Gff4::FlatRef *)out)
            ->SetStringField(0x17a1, (&((XML_Document_Node *)node)->GetAttribute(L"AttributeName", g_emptyString)));
    }
    {
        ((Gff4::FlatRef *)out)
            ->SetStringField(0x17a2, (&((XML_Document_Node *)node)->GetAttribute(L"SourceName", g_emptyString)));
    }
}

// The original unit sees this body (noinline, still called out of line); it
// changes how the callers' stack slots are shared.
__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value)
{
    if (field)
        *(unsigned char *)GetFieldPtr(field) = *value;
}

static __forceinline void SetDwordVal(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteVal(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetDwordById(Gff4::FlatRef *out, unsigned int id, unsigned int value)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), &value);
}

static __forceinline void SetFloatVal(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetVector4Val(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetVector4Field(out->GetTemplateView().FindFieldById(id), v);
}

// x, y and z only, as Vector3f's copy constructor.
static __forceinline void CopyXYZ(Math::Vector4f &out, const Vector3f &in)
{
    out.x = in.x;
    out.y = in.y;
    out.z = in.z;
}

static __forceinline void SetBoolById(Gff4::FlatRef *out, unsigned int id, bool value)
{
    unsigned char byte = value;
    out->SetByteField(out->GetTemplateView().FindFieldById(id), &byte);
}
// FUNCTION: 0x0059C110
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointRevolute(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    ECBase::ECString text;
    unsigned flags = 0;
    {
        int bits = node->GetAttribute(L"RevoluteFlags", g_emptyString).WideToLong();
        if (bits & 1)
            flags = 1;
        if (bits & 2)
            flags |= 2;
        if (bits & 4)
            flags |= 4;
    }
    WideStringStream stream;
    struct
    {
        Math::Vector4f high, low;
    } limit;
    CopyXYZ(limit.low, Vector3f::UnitZ());
    CopyXYZ(limit.high, Vector3f::UnitZ());
    stream.ResetWideStringStream(node->GetAttribute(L"Limit", g_emptyString));
    ReadVector3FromStream(&stream, &limit.low.x);
    ReadVector3FromStream(&stream, &limit.high.x);
    struct
    {
        float velocity, distance, force;
    } values;
    values.force = g_jointLimitInfinity;
    values.velocity = 0;
    unsigned char freeSpin = 0;
    stream.ResetWideStringStream(node->GetAttribute(L"Motor", g_emptyString));
    ReadFloatFromStream(&stream.stream, &values.force);
    ReadFloatFromStream(&stream.stream, &values.velocity);
    ReadByteFromStream(stream.stream, freeSpin);
    Math::Vector4f spring;
    unsigned mode;
    {
        float angle;
        text = node->GetAttribute(L"ProjectionAngle", g_emptyString);
        if (text.empty())
            angle = 0.08726640045642853f;
        else
            angle = text.WideToFloat();
        text = node->GetAttribute(L"ProjectionDistance", g_emptyString);
        if (text.empty())
            values.distance = 1.0f;
        else
            values.distance = text.WideToFloat();
        text = node->GetAttribute(L"Spring", g_emptyString);
        spring.x = 0.0f;
        spring.y = 0.0f;
        spring.z = 0.0f;
        if (text.empty())
            spring.v = reinterpret_cast<const Vector3f &>(Vector3::Zero()).simd;
        else
            ParseVector3Text(text, &spring.x);
        mode = 0;
        int m = node->GetAttribute(L"PROJECTIONMODE", g_emptyString).WideToLong();
        switch (m)
        {
        case 0:
            mode = 0;
            break;
        case 1:
            mode = 1;
            break;
        }
        SetVector4Val(ref, 0x17d4, &limit.low.x);
        SetVector4Val(ref, 0x17d5, &limit.high.x);
        SetFloatVal(ref, 0x17d6, &values.distance);
        SetFloatVal(ref, 0x17d7, &angle);
    }
    {
        unsigned modeValue = mode;
        SetDwordVal(ref, 0x17d8, &modeValue);
        SetVector4Val(ref, 0x17d9, &spring.x);
        SetFloatVal(ref, 0x17da, &values.force);
        SetFloatVal(ref, 0x17db, &values.velocity);
        unsigned char freeSpinOn = freeSpin != 0;
        SetByteVal(ref, 0x17dc, &freeSpinOn);
        SetDwordVal(ref, 0x17dd, &flags);
    }
}
// FUNCTION: 0x0059C740
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointSpherical(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    ECBase::ECString text;
    struct
    {
        Math::Vector4f swingSpring, swingAxis, jointSpring, swingLimit, twistSpring;
    } v;
    unsigned int mode;
    union {
        float distance;
        unsigned int modeValue;
    };
    text = node->GetAttribute(L"JointSpring", g_emptyString);
    v.jointSpring.x = 0.0f;
    v.jointSpring.y = 0.0f;
    v.jointSpring.z = 0.0f;
    if (text.empty())
        v.jointSpring.v = reinterpret_cast<const Vector3f &>(Vector3::Zero()).simd;
    else
        ParseVector3Text(text, &v.jointSpring.x);
    text = node->GetAttribute(L"ProjectionDistance", g_emptyString);
    if (text.empty())
        distance = 1.0f;
    else
        distance = text.WideToFloat();
    text = node->GetAttribute(L"SwingAxis", g_emptyString);
    v.swingAxis.x = 0.0f;
    v.swingAxis.y = 0.0f;
    v.swingAxis.z = 0.0f;
    if (text.empty())
        v.swingAxis.v = Vector3f::UnitZ().simd;
    else
        ParseVector3Text(text, &v.swingAxis.x);
    text = node->GetAttribute(L"SwingLimit", g_emptyString);
    v.swingLimit.x = 0.0f;
    v.swingLimit.y = 0.0f;
    v.swingLimit.z = 0.0f;
    if (text.empty())
        v.swingLimit.v = Vector3f::UnitZ().simd;
    else
        ParseVector3Text(text, &v.swingLimit.x);
    text = node->GetAttribute(L"SwingSpring", g_emptyString);
    v.swingSpring.x = 0.0f;
    v.swingSpring.y = 0.0f;
    v.swingSpring.z = 0.0f;
    if (text.empty())
        v.swingSpring.v = reinterpret_cast<const Vector3f &>(Vector3::Zero()).simd;
    else
        ParseVector3Text(text, &v.swingSpring.x);
    text = node->GetAttribute(L"TwistSpring", g_emptyString);
    v.twistSpring.x = 0.0f;
    v.twistSpring.y = 0.0f;
    v.twistSpring.z = 0.0f;
    if (text.empty())
        v.twistSpring.v = reinterpret_cast<const Vector3f &>(Vector3::Zero()).simd;
    else
        ParseVector3Text(text, &v.twistSpring.x);
    WideStringStream stream;
    struct
    {
        Math::Vector4f low, high;
    } twist;
    CopyXYZ(twist.low, Vector3f::UnitZ());
    CopyXYZ(twist.high, Vector3f::UnitZ());
    stream.ResetWideStringStream(node->GetAttribute(L"TwistLimit", g_emptyString));
    ReadVector3FromStream(&stream, &twist.low.x);
    ReadVector3FromStream(&stream, &twist.high.x);
    mode = 0;
    switch (node->GetAttribute(L"PROJECTIONMODE", g_emptyString).WideToLong())
    {
    case 0:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    }
    unsigned int flags = 0;
    int bits = node->GetAttribute(L"SphereFlags", g_emptyString).WideToLong();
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
    SetVector4Val(ref, 0x17ca, &v.swingAxis.x);
    SetFloatVal(ref, 0x17cb, &distance);
    SetVector4Val(ref, 0x17cc, &twist.low.x);
    SetVector4Val(ref, 0x17cd, &twist.high.x);
    SetVector4Val(ref, 0x17ce, &v.swingLimit.x);
    SetVector4Val(ref, 0x17cf, &v.twistSpring.x);
    SetVector4Val(ref, 0x17d0, &v.swingSpring.x);
    SetVector4Val(ref, 0x17d1, &v.jointSpring.x);
    modeValue = mode;
    SetDwordVal(ref, 0x17d2, &modeValue);
    SetDwordVal(ref, 0x17d3, &flags);
}

// FUNCTION: 0x005A2190
void GraphicsStructures::XMLToGff4Converter::ReadXMLEmitterAttachment(XML_Document_Node *node, Gff4::FlatRef *out)
{
    SetDwordById(out, 0x1866, ParseEmitterAttachmentType(&node->GetAttribute(L"Type", g_emptyString)));
    out->SetStringField(0x1867, &node->GetAttribute(L"Name", g_emptyString));
    SetBoolById(out, 0x18c6, node->GetAttribute(L"SpawnOnSurface", g_emptyString).WideToLong() != 0);
    SetBoolById(out, 0x18c7, node->GetAttribute(L"UseNormalForVelocity", g_emptyString).WideToLong() != 0);
}

// FUNCTION: 0x005A2580
void GraphicsStructures::XMLToGff4Converter::ReadXMLExport(XML_Document_Node *node, Gff4::FlatRef *out)
{
    unsigned int id;
    ECBase::ECString name = node->GetAttribute(L"ExportName", g_emptyString).ToLowerAscii();
    l0d4[name] = *out;
    out->SetStringField(0x17a4, &name);
    SetDwordVal(out, 0x185e, &(id = GetExportValueId(&node->GetAttribute(L"TagName", g_emptyString))));
    SetDwordVal(out, 0x17a5, &(id = ParseExportControllerType(&node->GetAttribute(L"ControllerType", g_emptyString))));
}

// FUNCTION: 0x005A4770
void GraphicsStructures::XMLToGff4Converter::ReadXMLClothAttachment(XML_Document_Node *node, Gff4::FlatRef *out)
{
    int type = ParseClothAttachmentType(&node->GetAttribute(L"Type", g_emptyString));
    unsigned int typeValue = type;
    SetDwordVal(out, 0x1851, &typeValue);
    SetBoolById(out, 0x1853, node->GetAttribute(L"TwoWayAttachment", g_emptyString).WideToLong() != 0);
    SetBoolById(out, 0x1854, node->GetAttribute(L"TearableAttachment", g_emptyString).WideToLong() != 0);
    if (type == 2 || type == 3)
    {
        out->SetStringField(0x1855, &node->GetAttribute(L"ShapeName", g_emptyString));
        if (type == 3)
        {
            Vector3f pos;
            ECBase::ECString localPos;
            localPos = node->GetAttribute(L"LocalPos", g_emptyString);
            if (!localPos.empty())
                ParseVector3Text(localPos, &pos.x);
            SetDwordById(out, 0x1856, node->GetAttribute(L"VertexID", g_emptyString).WideToLong());
            SetVector4Val(out, 0x1857, &pos.x);
        }
    }
}
// FUNCTION: 0x005A4AD0
void GraphicsStructures::XMLToGff4Converter::ReadXMLShape(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    Gff4::FlatFile *file = ref->file;
    unsigned type = ParseShapeType(&node->GetAttribute(L"Type", g_emptyString));
    struct
    {
        Math::Vector4f rotation, position;
    } v;
    v.rotation.x = 0.0f;
    v.rotation.y = 0.0f;
    v.rotation.z = 0.0f;
    v.rotation.w = 1.0f;
    v.position.x = 0.0f;
    v.position.y = 0.0f;
    v.position.z = 0.0f;
    v.position.w = 1.0f;
    ParseVector4Text(node->GetAttribute(L"Rotation", g_emptyString), &v.rotation.x);
    ParseVector4Text(node->GetAttribute(L"Position", g_emptyString), &v.position.x);
    unsigned group = ParseCollisionGroup(node->GetAttribute(L"CollisionGroup", g_emptyString));
    ECBase::ECString allow;
    allow = node->GetAttribute(L"AllowEmitterSpawn", g_emptyString);
    int enabled = allow.empty() ? 1 : allow.WideToLong();
    unsigned value = type;
    SetDwordVal(ref, 0x17aa, &value);
    ref->SetStringField(0x1861, &node->GetAttribute(L"Name", g_emptyString));
    ref->SetStringField(0x17ab, &node->GetAttribute(L"PMatName", g_emptyString));
    ref->SetFloat4Field(ref->GetTemplateView().FindFieldById(0x17ac), &v.rotation.x);
    ref->SetVector4Field((Gff4::FieldRef *)ref->GetTemplateView().FindFieldById(0x17ad), &v.position.x);
    {
        unsigned groupValue = group;
        SetDwordVal(ref, 0x1865, &groupValue);
    }
    unsigned char b;
    SetByteVal(ref, 0x17af, &(b = node->GetAttribute(L"GROUP_MASK_ALL", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x17b0, &(b = node->GetAttribute(L"GROUP_MASK_NONE", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x17b1, &(b = node->GetAttribute(L"GROUP_MASK_ITEMS", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x17b2, &(b = node->GetAttribute(L"GROUP_MASK_CREATURES", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x17b3, &(b = node->GetAttribute(L"GROUP_MASK_PLACEABLES", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x17b4, &(b = node->GetAttribute(L"GROUP_MASK_TRIGGERS", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x17b5,
               &(b = node->GetAttribute(L"GROUP_MASK_STATICGEOMETRY", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x1822, &(b = node->GetAttribute(L"GROUP_MASK_EFFECTS", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x1823, &(b = node->GetAttribute(L"GROUP_MASK_WAYPOINTS", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x17b6, &(b = node->GetAttribute(L"GROUP_MASK_NONWALKABLE", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x18a1, &(b = node->GetAttribute(L"GROUP_MASK_WALKABLE", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x1885, &(b = node->GetAttribute(L"GROUP_MASK_WATER", g_emptyString).EqualsNoCase(L"true")));
    SetByteVal(ref, 0x1897, &(b = node->GetAttribute(L"GROUP_MASK_TERRAIN_WALL", g_emptyString).EqualsNoCase(L"true")));
    b = enabled != 0;
    SetByteVal(ref, 0x1864, &b);
    SetByteVal(ref, 0x186c, &(b = node->GetAttribute(L"Fadeable", g_emptyString).EqualsNoCase(L"true")));
    float *volume = &shapeVolume;
    *volume = 0.0;
    switch (type)
    {
    case 2: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhyBox, 0));
        ref->SetStructRefFieldById(0x1b56, &shape);
        ReadXMLShapeBox(node, &shape);
        break;
    }
    case 3: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhyCapsule, 0));
        ref->SetStructRefFieldById(0x1b56, &shape);
        ReadXMLShapeCapsule(node, &shape);
        break;
    }
    case 1: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhySphere, 0));
        ref->SetStructRefFieldById(0x1b56, &shape);
        ReadXMLShapeSphere(node, &shape);
        break;
    }
    case 5: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhyMesh, 0));
        ref->SetStructRefFieldById(0x1b56, &shape);
        ReadPHYMeshShape(node, &shape);
        break;
    }
    case 4: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhyConvex, 0));
        ref->SetStructRefFieldById(0x1b56, &shape);
        StorePHYMeshShapeCookedData(node, &shape);
        break;
    }
    }
    SetFloatVal(ref, 0x1860, volume);
}
// FUNCTION: 0x005A5620
void GraphicsStructures::XMLToGff4Converter::ReadXMLJoint(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    struct
    {
        XML_Document_Node *node;
        float torque, force;
        unsigned type, value;
    } values;
    values.node = node;
    ECBase::ECString text;
    struct
    {
        Math::Vector4f normal1, axis1, normal2, axis2, anchor2, anchor1;
    } vectors;
    text = node->GetAttribute(L"LocalNormal1", g_emptyString);
    vectors.normal1.x = 0.0f;
    vectors.normal1.y = 0.0f;
    vectors.normal1.z = 0.0f;
    if (text.empty())
        vectors.normal1.v = reinterpret_cast<const Vector3f *>(Vector3::UnitX())->simd;
    else
        ParseVector3Text(text, &vectors.normal1.x);
    text = node->GetAttribute(L"LocalNormal2", g_emptyString);
    vectors.normal2.x = 0.0f;
    vectors.normal2.y = 0.0f;
    vectors.normal2.z = 0.0f;
    if (text.empty())
        vectors.normal2.v = reinterpret_cast<const Vector3f *>(Vector3::UnitX())->simd;
    else
        ParseVector3Text(text, &vectors.normal2.x);
    text = node->GetAttribute(L"LocalAnchor1", g_emptyString);
    vectors.anchor1.x = 0.0f;
    vectors.anchor1.y = 0.0f;
    vectors.anchor1.z = 0.0f;
    if (text.empty())
        vectors.anchor1.v = reinterpret_cast<const Vector3f &>(Vector3::Zero()).simd;
    else
        ParseVector3Text(text, &vectors.anchor1.x);
    text = node->GetAttribute(L"LocalAnchor2", g_emptyString);
    vectors.anchor2.x = 0.0f;
    vectors.anchor2.y = 0.0f;
    vectors.anchor2.z = 0.0f;
    if (text.empty())
        vectors.anchor2.v = reinterpret_cast<const Vector3f &>(Vector3::Zero()).simd;
    else
        ParseVector3Text(text, &vectors.anchor2.x);
    text = node->GetAttribute(L"LocalAxis1", g_emptyString);
    vectors.axis1.x = 0.0f;
    vectors.axis1.y = 0.0f;
    vectors.axis1.z = 0.0f;
    if (text.empty())
        vectors.axis1.v = Vector3f::UnitZ().simd;
    else
        ParseVector3Text(text, &vectors.axis1.x);
    text = node->GetAttribute(L"LocalAxis2", g_emptyString);
    vectors.axis2.x = 0.0f;
    vectors.axis2.y = 0.0f;
    vectors.axis2.z = 0.0f;
    if (text.empty())
        vectors.axis2.v = Vector3f::UnitZ().simd;
    else
        ParseVector3Text(text, &vectors.axis2.x);
    text = node->GetAttribute(L"MaxForce", g_emptyString);
    if (text.empty())
        values.force = g_jointLimitInfinity;
    else
        values.force = text.WideToFloat();
    text = node->GetAttribute(L"MaxTorque", g_emptyString);
    if (text.empty())
        values.torque = g_jointLimitInfinity;
    else
        values.torque = text.WideToFloat();
    values.type = ParseJointType(&node->GetAttribute(L"Type", g_emptyString));
    ref->SetStringField(0x17be, &node->GetAttribute(L"Target", g_emptyString));
    {
        values.value = values.type;
        SetDwordVal(ref, 0x17bf, &values.value);
        SetVector4Val(ref, 0x17c1, &vectors.normal1.x);
        SetVector4Val(ref, 0x17c2, &vectors.normal2.x);
        SetVector4Val(ref, 0x17c3, &vectors.anchor1.x);
        SetVector4Val(ref, 0x17c4, &vectors.anchor2.x);
        SetVector4Val(ref, 0x17c5, &vectors.axis1.x);
        SetVector4Val(ref, 0x17c6, &vectors.axis2.x);
        SetFloatVal(ref, 0x17c7, &values.force);
        SetFloatVal(ref, 0x17c8, &values.torque);
    }
    SetBoolById(ref, 0x17c9, node->GetAttribute(L"CollisionEnabled", g_emptyString).WideToLong() != 0);
    Gff4::FlatFile *file = ref->file;
    switch (values.type)
    {
    case 0: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyCylinder, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 1: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyJointD6, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointD6(values.node, &child);
        break;
    }
    case 2: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyDistance, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointDistance(values.node, &child);
        break;
    }
    case 3: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyFixed, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 4: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyPrismatic, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 5: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhy328, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 6: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyPrismaticSpring, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        break;
    }
    case 7: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyPulley, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointPulley(values.node, &child);
        break;
    }
    case 8: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyRevolute, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointRevolute(values.node, &child);
        break;
    }
    case 9: {
        Gff4::FlatRef child;
        file->GetRefAtOffset(&child, file->AllocStruct(tmplPhySpherical, 0));
        ref->SetStructRefFieldById(0x17c0, &child);
        ReadXMLJointSpherical(values.node, &child);
        break;
    }
    }
}
