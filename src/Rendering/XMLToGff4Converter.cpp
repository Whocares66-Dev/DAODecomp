// The original translation unit of the object 0x00596940..0x005AB8F0 (XMLToGff4Converter).

#include "PCH/GraphicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include "dao_vc8_intrin.h"
#include <intrin.h>
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <NxConvexShapeDesc.h>
#include <NxTriangleMeshShapeDesc.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <limits>
#include <istream>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <utility>
#include <vector>
#include "Physics/ConvexShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"
#include "Physics/ClothMeshPrototype.h"
#include "Physics/PhysicsManager.h"
#include "Gff4/FlatFile.h"

inline __declspec(noinline) int Gff4::FlatFile::AddString(void *name)
{
    wchar_t *s = *(wchar_t **)name;
    if (s == 0 || *s == L'\0')
    {
        return -1;
    }
    ECBase::ECString key(s);
    unsigned int result;
    if (strings.Contains(key))
    {
        unsigned int *v = &strings.GetOrDefault(key);
        return *v;
    }
    short *data = *(short **)name;
    unsigned int r = AppendData(2, 2, data, true, wcslen((wchar_t *)data) + 1);
    unsigned int value = r;
    refs.insert(RefMap::value_type(r, 0xE));
    strings.Insert(key, value);
    result = r;
    return result;
}

#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/StreamData.h"
#include "ECBase/ECDynArrayOps.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/ZeroVector4.h"
#include "XML_Document_Node.h"
#include "XMLParser3000/ExpatParser.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FlatRef.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "WideStringStream.h"
#include "ECBase/ECString.h"
#pragma intrinsic(_ReadWriteBarrier)

ECBase::ECString g_emptyString;

float g_jointLimitInfinity = std::numeric_limits<float>::infinity();

namespace Math
{
float __cdecl SphereVolume(float radius);

float __cdecl BoxVolume(float *extents);

float __cdecl CapsuleVolume(float length, float radius);

} // namespace Math

namespace GraphicsStructures
{
// 0x00599C40: the vector's first element, or null when it is empty; out of line
// with the vector in ecx.
template <class T> T *__fastcall VectorFrontOrNull(ECBase::ECDynArray<T> *v);

} // namespace GraphicsStructures
template __declspec(noinline) std::vector<long>::~vector();

__declspec(noinline) inline void Gff4::FlatRef::SetFloatField(void *field, const float *v)
{
    if (field)
    {
        float *p = (float *)GetFieldPtr(field);
        *p = *v;
    }
}

// The original unit sees this body (noinline, still called out of line); it
// changes how the callers' stack slots are shared.
__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value)
{
    if (field)
        *(unsigned char *)GetFieldPtr(field) = *value;
}

static __forceinline void SetFloat_g7(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetDword_g7(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByte_g7(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline ECBase::ECString &GetAttr_g7(XML_Document_Node *n, const ECBase::ECString &name,
                                                  const ECBase::ECString &def)
{
    return n->GetAttribute(name, const_cast<ECBase::ECString &>(def));
}

static __forceinline void *GetField_59DE20(Gff4::FlatRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    return out->GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline void SetOffset_59DE20(Gff4::FlatRef *out, unsigned int id, unsigned int v)
{
    out->SetOffsetField(GetField_59DE20(out, id), v);
}

static __forceinline void SetDword_59DE20(Gff4::FlatRef *out, unsigned int id, const unsigned int &v)
{
    out->SetDwordField(GetField_59DE20(out, id), &v);
}

static __forceinline void SetFloat_59DE20(Gff4::FlatRef *out, unsigned int id, const float &v)
{
    out->SetFloatField(GetField_59DE20(out, id), &v);
}

static __forceinline void SetByte_59DE20(Gff4::FlatRef *out, unsigned int id, const unsigned char &v)
{
    out->SetByteField(GetField_59DE20(out, id), &v);
}

static __forceinline void SetVector_59DE20(Gff4::FlatRef *out, unsigned int id, const Math::Vector4f &v)
{
    out->SetVector4Field(static_cast<Gff4::FieldRef *>(GetField_59DE20(out, id)), &v.x);
}

static __forceinline void SetFloatFieldByValue_599300(Gff4::FlatRef *ref, unsigned int id, float value)
{
    ref->SetFloatField(ref->GetTemplateView().FindFieldById(id), &value);
}

static __forceinline void AddTemplateField(Gff4::Template &t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}

static __forceinline ECBase::ECString &GetAttr(XML_Document_Node *n, const ECBase::ECString &name,
                                               const ECBase::ECString &def)
{
    return n->GetAttribute(name, const_cast<ECBase::ECString &>(def));
}

// Points a prototype at the parsed vertex (xyz floats) and triangle (3 indices) lists for cooking.
static __forceinline void SetCookSource(Physics::ConvexShapePrototype &shape, std::vector<float> *vertices,
                                        std::vector<unsigned> *indices)
{
    shape.field_0xF8 = &(*indices)[0];
    shape.field_0xF4 = &(*vertices)[0];
    shape.field_0xE0 = vertices->size() / 3;
    shape.field_0xE4 = indices->size() / 3;
    shape.field_0xE8 = 3 * sizeof(float);
    shape.field_0xEC = sizeof(unsigned);
}

static __forceinline void SetCookSource(Physics::MeshShapePrototype &shape, std::vector<float> *vertices,
                                        std::vector<unsigned> *indices)
{
    shape.triangleIndices = &(*indices)[0];
    shape.vertices = &(*vertices)[0];
    shape.vertexCount = vertices->size() / 3;
    shape.triangleCount = indices->size() / 3;
    shape.vertexStrideBytes = 3 * sizeof(float);
    shape.indexSizeBytes = sizeof(unsigned);
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0

} // namespace GraphicsStructures
// ---- from g5.cpp

struct AgeMapColor_598010
{
    float v[4];
    __forceinline AgeMapColor_598010(float r, float g, float b, float a)
    {
        v[0] = r;
        v[1] = g;
        v[2] = b;
        v[3] = a;
    }
};

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<unsigned short> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase
// The XML drive tuple stores the drive type followed by spring, damping, and force limit.
typedef std::pair<unsigned int, Vector3> JointDrive;

static __forceinline JointDrive DefaultJointDrive()
{
    return JointDrive(0, Vector3(0.0f, 0.0f, g_jointLimitInfinity));
}

typedef Math::Vector4f Vec4;

static __forceinline void SetDwordRefById(Gff4::FlatRef *ref, unsigned int id, const unsigned int &val)
{
    ref->SetDwordField(ref->GetTemplateView().FindFieldById(id), &val);
}

static __forceinline void SetFloatById(Gff4::FlatRef *ref, unsigned int id, const float &val)
{
    ref->SetFloatField(ref->GetTemplateView().FindFieldById(id), &val);
}

static __forceinline void WriteJointDrive(Gff4::FlatRef *ref, unsigned int firstField, const JointDrive &drive)
{
    SetDwordRefById(ref, firstField, drive.first);
    SetFloatById(ref, firstField + 1, drive.second.x);
    SetFloatById(ref, firstField + 2, drive.second.y);
    SetFloatById(ref, firstField + 3, drive.second.z);
}

static __forceinline void WriteJointLimit(Gff4::FlatRef *ref, unsigned int id, const Vec4 &limit)
{
    ref->SetVector4Field(reinterpret_cast<Gff4::FieldRef *>(ref->GetTemplateView().FindFieldById(id)), &limit.x);
}

#include <wchar.h>
#include "Gff4/Field.h"
#include "Gff4/TypeWord.h"
#include <algorithm>

namespace Gff4
{
static __forceinline void InitializeField(Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

} // namespace Gff4
static __forceinline void InitializeField(Gff4::Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

namespace Gff4
{
static __forceinline int AddUniqueTemplate(ECBase::ECDynArray<Template> &templates, const Template &sorted)
{
    int idx = templates.IndexOf(sorted);
    if (idx == -1)
    {
        idx = templates.size();
        templates.push_back(sorted);
    }
    return idx;
}

} // namespace Gff4
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "Gff4/FlatListRef.h"

// Inline in the original: the unwind map calls the out-of-line copies, the
// normal path destroys the locals with no call.

namespace GraphicsStructures
{
static __forceinline Gff4::FlatRef NullRef()
{
    Gff4::FlatRef ref;
    ref.file = 0;
    return ref;
}

static __forceinline void StoreDword(Gff4::FlatRef &ref, unsigned int id, const unsigned int &value)
{
    ref.SetDwordField(ref.GetTemplateView().FindFieldById(id), &value);
}

static __forceinline void StoreDwordValue(Gff4::FlatRef &ref, unsigned int id, unsigned int value)
{
    ref.SetDwordField(ref.GetTemplateView().FindFieldById(id), &value);
}

static __forceinline void StoreVector(Gff4::FlatRef &ref, unsigned int id, const Math::Vector4f &v, float w)
{
    Math::Vector4f value(v.x, v.y, v.z, w);
    ref.SetVector4Field((Gff4::FieldRef *)ref.GetTemplateView().FindFieldById(id), &value.x);
}

} // namespace GraphicsStructures
#pragma intrinsic(_ReadBarrier, _WriteBarrier, _ReadWriteBarrier)

static __forceinline unsigned char *ModelDataBegin(std::vector<unsigned char> &data)
{
    if (!data.empty())
        return &*data.begin();
    return 0;
}

static __forceinline void WriteModelChildEntry(const std::pair<Gff4::FlatFile *, unsigned> &entry, Gff4::FlatRef child)
{
    unsigned offset = static_cast<unsigned char *>(child.GetDataPtr()) - ModelDataBegin(entry.first->data);
    reinterpret_cast<unsigned *>(entry.second + ModelDataBegin(entry.first->data))[1] = offset;
    // The first word identifies a struct reference and its template.
    unsigned tag = child.index | 0x40000000;
    reinterpret_cast<unsigned *>(entry.second + ModelDataBegin(entry.first->data))[0] = tag;
}

template <> GraphicsStructures::Array<Math::Vector4f>::~Array() throw();

// FUNCTION: 0x00596940
ECBase::ECString XML_Document_Node::GetName()
{
    return XML_Document_Node_data;
}

// FUNCTION: 0x00596960
ECBase::ECString XML_Document_Node::GetText()
{
    return text;
}

// The literal is the caller's temporary (no /GS buffer cookie).
static __forceinline bool EqualsNoCase(ECBase::ECString *name, const ECBase::ECString &other)
{
    return name->EqualsNoCase(*(ECBase::ECString *)&other);
}

// FUNCTION: 0x00596980
int GraphicsStructures::XMLToGff4Converter::ParseExportControllerType(ECBase::ECString *name)
{
    ECBase::ECString *s = name;
    if (s->EqualsNoCase(L"Vector3"))
        return 0;
    if (s->EqualsNoCase(L"Vector4"))
        return 1;
    if (s->EqualsNoCase(L"Quaternion"))
        return 2;
    if (s->EqualsNoCase(L"Float32"))
        return 3;
    if (s->EqualsNoCase(L"Float64"))
        return 4;
    if (s->EqualsNoCase(L"Int32"))
        return 5;
    if (s->EqualsNoCase(L"Gob_Vector3"))
        return 6;
    if (s->EqualsNoCase(L"Gob_Vector4"))
        return 7;
    if (s->EqualsNoCase(L"Gob_Quaternion"))
        return 8;
    if (s->EqualsNoCase(L"Color4"))
        return 9;
    return s->EqualsNoCase(L"UInt32") ? 0xa : -1;
}

// FUNCTION: 0x00596AA0
int GraphicsStructures::XMLToGff4Converter::ParseEmitterType(void *name)
{
    return ((ECBase::ECString *)name)->EqualsNoCase(L"Explosion") != 0;
}

// FUNCTION: 0x00596AC0
unsigned char GraphicsStructures::XMLToGff4Converter::ParseFlipbookType(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    unsigned char r = 0;
    if (s->EqualsNoCase(L"ContactSheet"))
    {
        r = 1;
    }
    else if (s->EqualsNoCase(L"Volume"))
    {
        r = 2;
    }
    return r;
}

// FUNCTION: 0x00596B00
int GraphicsStructures::XMLToGff4Converter::ParseOrientationBehavior(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"BillboardToEmitterZ"))
        return 1;
    if (s->EqualsNoCase(L"BillboardToWorldZ"))
        return 2;
    if (s->EqualsNoCase(L"AlignedToParticleDirection"))
        return 3;
    return s->EqualsNoCase(L"AlignedToWorldZ") ? 4 : 0;
}

// FUNCTION: 0x00596B80
int GraphicsStructures::XMLToGff4Converter::ParseParticleInheritance(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"InheritFromEmitter"))
        return 1;
    if (s->EqualsNoCase(L"InheritFromParent"))
        return 2;
    if (s->EqualsNoCase(L"InheritFromObjectBase"))
        return 3;
    if (s->EqualsNoCase(L"InheritFromParentToolsetHack"))
        return 4;
    return s->EqualsNoCase(L"InheritFromObjectBaseToolsetHack") ? 5 : 0;
}

// FUNCTION: 0x00596C20
int GraphicsStructures::XMLToGff4Converter::ParseCollisionObjectType(const ECBase::ECString &staticValue,
                                                                     const ECBase::ECString &kinematicValue)
{
    ECBase::ECString *s = &const_cast<ECBase::ECString &>(staticValue);
    if (s->EqualsNoCase(L"true") != 0)
    {
        return 2;
    }
    ECBase::ECString *k = &const_cast<ECBase::ECString &>(kinematicValue);
    char r = k->EqualsNoCase(L"true");
    return (r != 0) ? 1 : 0;
}

// FUNCTION: 0x00596C60
int GraphicsStructures::XMLToGff4Converter::ParseShapeType(ECBase::ECString *typeName)
{
    ECBase::ECString *s = typeName;
    if (s->EqualsNoCase(L"Box"))
        return 2;
    if (s->EqualsNoCase(L"Capsule"))
        return 3;
    if (s->EqualsNoCase(L"Sphere"))
        return 1;
    if (s->EqualsNoCase(L"Mesh"))
        return 5;
    return s->EqualsNoCase(L"Convex") ? 4 : -1;
}

// FUNCTION: 0x00596CF0
int GraphicsStructures::XMLToGff4Converter::ParseJointType(ECBase::ECString *typeName)
{
    ECBase::ECString *s = typeName;
    if (s->EqualsNoCase(L"Cylindrical"))
    {
        return 0;
    }
    if (s->EqualsNoCase(L"6DOF"))
    {
        return 1;
    }
    if (s->EqualsNoCase(L"Distance"))
    {
        return 2;
    }
    if (s->EqualsNoCase(L"Fixed"))
    {
        return 3;
    }
    if (s->EqualsNoCase(L"PointInPlane"))
    {
        return 4;
    }
    if (s->EqualsNoCase(L"PointOnLine"))
    {
        return 5;
    }
    if (s->EqualsNoCase(L"Prismatic"))
    {
        return 6;
    }
    if (s->EqualsNoCase(L"Pulley"))
    {
        return 7;
    }
    if (s->EqualsNoCase(L"Revolute"))
    {
        return 8;
    }
    return s->EqualsNoCase(L"Spherical") ? 9 : -1;
}

// FUNCTION: 0x00596DF0
int GraphicsStructures::XMLToGff4Converter::ParseClothAttachmentType(void *typeName)
{
    ECBase::ECString *s = (ECBase::ECString *)typeName;
    if (s->EqualsNoCase(L"CollidingShapes"))
    {
        return 1;
    }
    if (s->EqualsNoCase(L"Shape"))
    {
        return 2;
    }
    return s->EqualsNoCase(L"Vertex") ? 3 : 0;
}

// FUNCTION: 0x00596E40
int GraphicsStructures::XMLToGff4Converter::ParseCollisionGroup(const ECBase::ECString &groupName)
{
    ECBase::ECString &name = const_cast<ECBase::ECString &>(groupName);
    bool b;
    {
        b = name.EqualsNoCase("None");
    }
    if (b)
    {
        return 0;
    }
    {
        b = name.EqualsNoCase("Particles");
    }
    if (b)
    {
        return 1;
    }
    {
        b = name.EqualsNoCase("Cloth");
    }
    if (b)
    {
        return 2;
    }
    {
        b = name.EqualsNoCase("Creatures");
    }
    if (b)
    {
        return 3;
    }
    {
        b = name.EqualsNoCase("Controllers");
    }
    return b ? 4 : 0;
}

// FUNCTION: 0x00597000
int GraphicsStructures::XMLToGff4Converter::ParseEmitterAttachmentType(ECBase::ECString *name)
{
    bool bVar1;
    bVar1 = EqualsNoCase(name, "AllShapes");
    if (bVar1)
    {
        return 1;
    }
    bVar1 = EqualsNoCase(name, "Node");
    if (bVar1)
    {
        return 2;
    }
    bVar1 = EqualsNoCase(name, "Shape");
    if (bVar1)
    {
        return 3;
    }
    bVar1 = EqualsNoCase(name, "ParentCrust");
    return bVar1 ? 4 : 1;
}

// ---- from g5.cpp

// FUNCTION: 0x00597170
void GraphicsStructures::XMLToGff4Converter::ReadXMLVertexData(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString trimmed = xmlNode->GetText().Trim(L" \t\n");
    ParseFloatListText(trimmed, &v05c);
    f9c = true;
}

// FUNCTION: 0x00597220
void GraphicsStructures::XMLToGff4Converter::ReadXMLIndexData(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString trimmed = xmlNode->GetText().Trim(L" \t\n");
    ParseIntListText(trimmed, &v06c);
    f9d = true;
}

// FUNCTION: 0x00597530
int __stdcall GraphicsStructures::ParseNodeType(const ECBase::ECString &nodeName)
{
    ECBase::ECString *name = &const_cast<ECBase::ECString &>(nodeName);
    if (name->EqualsNoCase(L"ModelHierarchy"))
        return 1;
    if (name->EqualsNoCase(L"NodeMesh") || name->EqualsNoCase(L"MeshHierarchy"))
        return 2;
    if (name->EqualsNoCase(L"Node") || name->EqualsNoCase(L"BoneHierarchy"))
        return 3;
    if (name->EqualsNoCase(L"NodePointLight") || name->EqualsNoCase(L"NodeLightHierarchy"))
        return 4;
    if (name->EqualsNoCase(L"NodeAmbientLight"))
        return 5;
    if (name->EqualsNoCase(L"NodeLightProbe"))
        return 6;
    if (name->EqualsNoCase(L"NodeEmitter"))
        return 7;
    if (name->EqualsNoCase(L"AgeMap"))
        return 8;
    if (name->EqualsNoCase(L"AgeMapElement"))
        return 9;
    if (name->EqualsNoCase(L"SpawnVolume"))
        return 10;
    if (name->EqualsNoCase(L"Flipbook"))
        return 11;
    if (name->EqualsNoCase(L"SplatParticle"))
        return 32;
    if (name->EqualsNoCase(L"EmitterAttachments"))
        return 12;
    if (name->EqualsNoCase(L"EmitterAttachment"))
        return 13;
    if (name->EqualsNoCase(L"NodeTerrain"))
        return 14;
    if (name->EqualsNoCase(L"NodeCloth"))
        return 15;
    if (name->EqualsNoCase(L"MeshGroup"))
        return 16;
    if (name->EqualsNoCase(L"ClothAttachments"))
        return 17;
    if (name->EqualsNoCase(L"Attachment"))
        return 18;
    if (name->EqualsNoCase(L"VertexMasses"))
        return 19;
    if (name->EqualsNoCase(L"VertexFlags"))
        return 20;
    if (name->EqualsNoCase(L"Translation"))
        return 21;
    if (name->EqualsNoCase(L"Rotation"))
        return 22;
    if (name->EqualsNoCase(L"Scale"))
        return 31;
    if (name->EqualsNoCase(L"Attribute"))
        return 23;
    if (name->EqualsNoCase(L"Export"))
        return 24;
    if (name->EqualsNoCase(L"BoundingBox"))
        return 25;
    if (name->EqualsNoCase(L"Data"))
        return 26;
    if (name->EqualsNoCase(L"NodeCrustHierarchy"))
        return 27;
    if (name->EqualsNoCase(L"NodeUsePoint"))
        return 28;
    if (name->EqualsNoCase(L"NodeSnaptoPoint"))
        return 29;
    return name->EqualsNoCase(L"NodeEmitterTarget") ? 30 : 0;
}

struct FlatRefLocal
{
    int v[4];
};

// From src/Resources/0x00597A20_Gff4_FlatRef_SetStructRefFieldById.cpp
// FUNCTION: 0x00597A20
void Gff4::FlatRef::SetStructRefFieldById(unsigned int fieldId, void *structRef)
{
    FlatRefLocal local;
    SetStructRefField(
        reinterpret_cast<FieldRef *>(static_cast<TemplateView *>(GetTemplateView(&local))->FindFieldById(fieldId)),
        static_cast<FlatRef *>(structRef));
}

// From src/Resources/0x00597A60_Gff4_FlatRef_SetDword4Field.cpp
// FUNCTION: 0x00597A60
void Gff4::FlatRef::SetDword4Field(void *field, const unsigned int *v)
{
    if (field)
    {
        unsigned int *p = (unsigned int *)GetFieldPtr(field);
        p[0] = v[0];
        p[1] = v[1];
        p[2] = v[2];
        p[3] = v[3];
    }
}

// From src/Resources/0x00597A90_Gff4_FlatRef_SetFloat16Field.cpp
// FUNCTION: 0x00597A90
void Gff4::FlatRef::SetFloat16Field(unsigned int fieldId, float *matrix)
{
    if (fieldId)
    {
        __m128 *p = (__m128 *)GetFieldPtr((void *)fieldId);
        const __m128 *m = (const __m128 *)matrix;
        p[0] = m[0];
        p[1] = m[1];
        p[2] = m[2];
        p[3] = m[3];
    }
}

// From src/Resources/0x00597AD0_Gff4_FlatRef_SetFloat4Field.cpp
// FUNCTION: 0x00597AD0
void Gff4::FlatRef::SetFloat4Field(void *field, const float *src)
{
    if (field)
    {
        float *p = (float *)GetFieldPtr(field);
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        p[3] = src[3];
    }
}

// FUNCTION: 0x00597B20
Physics::MemoryStream *GraphicsStructures::XMLToGff4Converter::CookClothMesh(MeshChunk *,
                                                                             std::vector<unsigned int> *vertexMasses,
                                                                             std::vector<unsigned int> *vertexFlags)
{
    Physics::ClothMeshPrototype desc;
    desc.numVertices = meshChunk->vertexCount;
    VertexElement *elements = meshChunk->vertexElements;
    desc.pointStrideBytes = GetVertexStride(elements);
    desc.points = meshChunk->indexData;
    desc.numTriangles = static_cast<int>(meshChunk->indexCount) / 3;
    desc.triangleStrideBytes = meshChunk->indexFormat != 0 ? 4 : 2;
    desc.triangles = meshChunk->vertexData;
    if (!vertexMasses->empty())
    {
        desc.vertexMassStrideBytes = 4;
        desc.vertexMasses = &(*vertexMasses)[0];
    }
    else
    {
        desc.vertexMasses = 0;
    }
    if (!vertexFlags->empty())
    {
        desc.vertexFlagStrideBytes = 4;
        desc.vertexFlags = &(*vertexFlags)[0];
    }
    else
    {
        desc.vertexFlags = 0;
    }
    desc.reserved30 = 0;
    if (!vertexFlags->empty())
        desc.flags |= 0x100;
    else
        desc.flags &= ~0x100u;

    Physics::MemoryStream *stream = new Physics::MemoryStream();
    if (stream == 0)
        return 0;
    if (!Physics::PhysicsManager::Get()->CookClothMesh(&desc, stream))
    {
        delete stream;
        stream = 0;
    }
    return stream;
}

// FUNCTION: 0x00597CF0 NxTriangleMeshShapeDesc::isValid

// FUNCTION: 0x00597F60
void GraphicsStructures::XMLToGff4Converter::ReadXMLAgeMap(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    Gff4::TemplateView tmp;
    Gff4::FlatRef *flat = flatRef;
    // One full expression, as the original: the literal's temporary string lives
    // until SetDwordField has returned.
    flat->SetDwordField(((Gff4::TemplateView *)flat->GetTemplateView(&tmp))->FindFieldById(0x1797),
                        (unsigned int *)&(xmlNode = (XML_Document_Node *)((ECBase::ECString *)&xmlNode->GetAttribute(
                                                                              L"Count", g_emptyString))
                                                        ->WideToLong()));
}

struct NameLiteral_5982A0 : ECBase::ECString
{
    NameLiteral_5982A0(const wchar_t *s) : ECBase::ECString(s)
    {
    }
    ~NameLiteral_5982A0()
    {
    }
};

struct SpawnVolumeVectors_5982A0
{
    __declspec(align(16)) float axis[4];
    __declspec(align(16)) float maxc[4];
    __declspec(align(16)) float minc[4];
};

// FUNCTION: 0x00598010
void GraphicsStructures::XMLToGff4Converter::ReadXMLAgeMapElement(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    __declspec(align(16)) float color[4];
    color[0] = 0.0f;
    color[1] = 0.0f;
    color[2] = 0.0f;
    ParseVector3Text(xmlNode->GetAttribute(L"Color", g_emptyString), color);
    AgeMapColor_598010 copy(color[0], color[1], color[2], xmlNode->GetAttribute(L"Alpha", g_emptyString).WideToFloat());
    {
        float f;
        flatRef->SetFloatField(flatRef->GetTemplateView().FindFieldById(0x1798),
                               &(f = xmlNode->GetAttribute(L"PercentLifeElapsed", g_emptyString).WideToFloat()));
    }
    {
        float f;
        flatRef->SetFloatField(flatRef->GetTemplateView().FindFieldById(0x1799),
                               &(f = xmlNode->GetAttribute(L"XScale", g_emptyString).WideToFloat()));
    }
    {
        float f;
        flatRef->SetFloatField(flatRef->GetTemplateView().FindFieldById(0x179a),
                               &(f = xmlNode->GetAttribute(L"YScale", g_emptyString).WideToFloat()));
    }
    flatRef->SetDword4Field(flatRef->GetTemplateView().FindFieldById(0x179b), (unsigned int *)copy.v);
}

// FUNCTION: 0x005982A0
void GraphicsStructures::XMLToGff4Converter::ReadXMLSpawnVolume(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    Gff4::TemplateView tmp;
    SpawnVolumeVectors_5982A0 vectors;
    float *axis = vectors.axis;
    float *minc = vectors.minc;
    float *maxc = vectors.maxc;
    ECBase::ECString type(xmlNode->GetAttribute(NameLiteral_5982A0(L"SpawnVolumeType"), NameLiteral_5982A0(L"Mesh")));
    int kind = 0;
    axis[0] = 0.0f;
    axis[1] = 0.0f;
    axis[2] = 0.0f;
    minc[0] = 0.0f;
    minc[1] = 0.0f;
    minc[2] = 0.0f;
    maxc[0] = 0.0f;
    maxc[1] = 0.0f;
    maxc[2] = 0.0f;
    if (type.EqualsNoCase(L"Sphere") == 1)
    {
        kind = 1;
        flatRef->SetFloatField(
            flatRef->GetTemplateView(&tmp)->FindFieldById(0x188e),
            &(const float &)(xmlNode->GetAttribute(NameLiteral_5982A0(L"Radius"), NameLiteral_5982A0(L"1"))
                                 .WideToFloat()));
    }
    else if (type.EqualsNoCase(L"Cylinder") == 1)
    {
        kind = 2;
        ParseVector3Text(xmlNode->GetAttribute(NameLiteral_5982A0(L"Axis"), NameLiteral_5982A0(L"0 0 1")), axis);
        flatRef->SetFloatField(
            flatRef->GetTemplateView(&tmp)->FindFieldById(0x188e),
            &(const float &)(xmlNode->GetAttribute(NameLiteral_5982A0(L"Radius"), NameLiteral_5982A0(L"1"))
                                 .WideToFloat()));
        flatRef->SetFloatField(
            flatRef->GetTemplateView(&tmp)->FindFieldById(0x188f),
            &(const float &)(xmlNode->GetAttribute(NameLiteral_5982A0(L"Length"), NameLiteral_5982A0(L"1"))
                                 .WideToFloat()));
        flatRef->SetVector4Field(flatRef->GetTemplateView(&tmp)->FindFieldById(0x1890), axis);
    }
    else if (type.EqualsNoCase(L"Box") == 1)
    {
        kind = 3;
        ParseVector3Text(xmlNode->GetAttribute(NameLiteral_5982A0(L"MinCorner"), NameLiteral_5982A0(L"0 0 0")), minc);
        ParseVector3Text(xmlNode->GetAttribute(NameLiteral_5982A0(L"MaxCorner"), NameLiteral_5982A0(L"1 1 1")), maxc);
        flatRef->SetVector4FieldById(0x1891, minc);
        flatRef->SetVector4FieldById(0x1892, maxc);
    }
    flatRef->SetByteField(flatRef->GetTemplateView(&tmp)->FindFieldById(0x188d),
                          &(const unsigned char &)((unsigned char)kind));
    flatRef->SetByteField(
        flatRef->GetTemplateView(&tmp)->FindFieldById(0x179d),
        &(const unsigned char &)((
            unsigned char)(xmlNode->GetAttribute(NameLiteral_5982A0(L"SpawnWithinVolume"), g_emptyString)
                               .WideToLong() != 0)));
    flatRef->SetByteField(
        flatRef->GetTemplateView(&tmp)->FindFieldById(0x179e),
        &(const unsigned char &)((
            unsigned char)(xmlNode->GetAttribute(NameLiteral_5982A0(L"InvertSpawnVolumeNormals"), g_emptyString)
                               .WideToLong() != 0)));
    flatRef->SetByteField(
        flatRef->GetTemplateView(&tmp)->FindFieldById(0x1893),
        &(const unsigned char &)((
            unsigned char)(xmlNode->GetAttribute(NameLiteral_5982A0(L"UseVolumeNormalsForDirection"), g_emptyString)
                               .WideToLong() != 0)));
}

// FUNCTION: 0x005988F0
void GraphicsStructures::XMLToGff4Converter::ReadXMLTranslation(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    __declspec(align(16)) float value[4];
    value[0] = 0.0f;
    value[1] = 0.0f;
    value[2] = 0.0f;
    value[3] = 1.0f;
    ParseVector4Text(xmlNode->GetText(), value);
    flatRef->SetVector4Field((Gff4::FieldRef *)flatRef->GetTemplateView().FindFieldById(0x179f), value);
}

// FUNCTION: 0x005989A0
void GraphicsStructures::XMLToGff4Converter::ReadXMLRotation(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    ParseVector4Text(xmlNode->GetText(), v);
    flatRef->SetFloat4Field(flatRef->GetTemplateView().FindFieldById(0x17a0), v);
}

// FUNCTION: 0x00598A50
void GraphicsStructures::XMLToGff4Converter::ReadXMLScale(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    float scale;
    ParseFloatText(xmlNode->GetText(), &scale);
    flatRef->SetFloatField(flatRef->GetTemplateView().FindFieldById(0x1886), &scale);
}

// FUNCTION: 0x00598AF0
void GraphicsStructures::XMLToGff4Converter::ReadXMLVertexMasses(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString text;
    text = xmlNode->GetText().Trim(L" \t\n");
    if (text.length() > 0)
    {
        ParseFloatListText(text, &clothPoints);
    }
}

static __forceinline void SetCollisionFloat(Gff4::FlatRef *ref, unsigned int fieldId, const float &value)
{
    ref->SetFloatField(ref->GetTemplateView().FindFieldById(fieldId), &value);
}

static __forceinline void SetCollisionDword(Gff4::FlatRef *ref, unsigned int fieldId, const unsigned int &value)
{
    ref->SetDwordField(ref->GetTemplateView().FindFieldById(fieldId), &value);
}

// FUNCTION: 0x00598BD0
void GraphicsStructures::XMLToGff4Converter::ReadXMLVertexFlags(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString text;
    text = xmlNode->GetText().Trim(L" \t\n");
    if (text.length() > 0)
    {
        ParseIntListText(text, &clothIndices);
    }
}

// NONMATCHING: 13 bytes differ; VC8 moves mov ebp,ecx two rows later (+0x35 to +0x43) across independent stack loads (exact size 543)
// FUNCTION: 0x00598CB0
void GraphicsStructures::XMLToGff4Converter::ReadXMLCollisionObject(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    ECBase::ECString densityText;
    densityText = node->GetAttribute(L"Density", g_emptyString);
    SetCollisionFloat(ref, 0x17a8, densityText.empty() ? 10.0f : densityText.WideToFloat());

    SetCollisionDword(ref, 0x17a9,
                      ParseCollisionObjectType(node->GetAttribute(L"Static", g_emptyString),
                                               node->GetAttribute(L"Kinematic", g_emptyString)));
    SetCollisionDword(ref, 0x1865, ParseCollisionGroup(node->GetAttribute(L"CollisionGroup", g_emptyString)));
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

// FUNCTION: 0x00598FD0
void GraphicsStructures::XMLToGff4Converter::ReadXMLShapeBox(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    __declspec(align(16)) float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[0] = xmlNode->GetAttribute(L"DimX", g_emptyString).WideToFloat();
    v[1] = xmlNode->GetAttribute(L"DimY", g_emptyString).WideToFloat();
    v[2] = xmlNode->GetAttribute(L"DimZ", g_emptyString).WideToFloat();
    v[3] = 0.0f;
    flatRef->SetVector4Field(flatRef->GetTemplateView().FindFieldById(0x17b7), v);
    shapeVolume = Math::BoxVolume(v);
}

// FUNCTION: 0x00599130
void GraphicsStructures::XMLToGff4Converter::ReadXMLShapeCapsule(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    SetFloatFieldByValue_599300(flatRef, 0x17b8, xmlNode->GetAttribute(L"Radius", g_emptyString).WideToFloat());
    SetFloatFieldByValue_599300(flatRef, 0x17b9, xmlNode->GetAttribute(L"Height", g_emptyString).WideToFloat());
    shapeVolume = Math::CapsuleVolume(xmlNode->GetAttribute(L"Height", g_emptyString).WideToFloat(),
                                      xmlNode->GetAttribute(L"Radius", g_emptyString).WideToFloat());
}

// FUNCTION: 0x00599300
void GraphicsStructures::XMLToGff4Converter::ReadXMLShapeSphere(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    SetFloatFieldByValue_599300(flatRef, 0x17b8, xmlNode->GetAttribute(L"Radius", g_emptyString).WideToFloat());
    shapeVolume = Math::SphereVolume(xmlNode->GetAttribute(L"Radius", g_emptyString).WideToFloat());
}

// FUNCTION: 0x00599400
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointDistance(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString text;
    text = xmlNode->GetAttribute(L"Spring", g_emptyString);
    Vector3f spring;
    if (text.empty())
        spring.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &spring.x);

    text = xmlNode->GetAttribute(L"MinDistance", g_emptyString);
    float minD = text.empty() ? 0.0f : text.WideToFloat();
    text = xmlNode->GetAttribute(L"MaxDistance", g_emptyString);
    float maxD = text.empty() ? 0.0f : text.WideToFloat();
    text = xmlNode->GetAttribute(L"DistanceFlags", g_emptyString);
    unsigned int flags = text.empty() ? 0 : text.WideToLong();

    flatRef->SetFloatField(flatRef->GetTemplateView().FindFieldById(0x17de), &minD);
    flatRef->SetFloatField(flatRef->GetTemplateView().FindFieldById(0x17df), &maxD);
    flatRef->SetVector4Field(flatRef->GetTemplateView().FindFieldById(0x17e0), &spring.x);
    flatRef->SetDwordField(flatRef->GetTemplateView().FindFieldById(0x17e1), &flags);
}

// FUNCTION: 0x005996E0
Physics::MemoryStream *GraphicsStructures::XMLToGff4Converter::CookPHYMeshShape(void *vertexList, void *indexList,
                                                                                bool convex, int heightFieldAxis,
                                                                                float heightFieldExtent)
{
    using namespace Physics;
    std::vector<float> *vertices = static_cast<std::vector<float> *>(vertexList);
    std::vector<unsigned> *indices = static_cast<std::vector<unsigned> *>(indexList);
    MemoryStream *stream = new MemoryStream;
    if (!stream)
        return 0;

    if (convex)
    {
        ConvexShapePrototype shape;
        SetCookSource(shape, vertices, indices);
        PhysicsManager::Get()->CookConvexMesh(&shape, stream);
        shape.field_0xF8 = 0;
        shape.field_0xF4 = 0;
        PhysicsManager *manager = PhysicsManager::Get();
        NxConvexShapeDesc desc;
        desc.meshData = manager->sdk->createConvexMesh(stream->MakeReadStream());
    }
    else
    {
        MeshShapePrototype shape;
        SetCookSource(shape, vertices, indices);
        if (heightFieldAxis)
        {
            shape.hasHeightFieldAxis = true;
            shape.heightFieldVerticalExtent = heightFieldExtent;
            shape.heightFieldVerticalAxis = heightFieldAxis;
        }
        PhysicsManager::Get()->CookTriangleMesh(&shape, stream);
        shape.triangleIndices = 0;
        shape.vertices = 0;
        PhysicsManager *manager = PhysicsManager::Get();
        NxTriangleMeshShapeDesc desc;
        desc.meshData = manager->sdk->createTriangleMesh(stream->MakeReadStream());
    }
    return stream;
}

namespace GraphicsStructures
{
template <class T> T *__fastcall VectorFrontOrNull(ECBase::ECDynArray<T> *v)
{
    if (!v->empty())
        return &v->front();
    return 0;
}

} // namespace GraphicsStructures
// FUNCTION: 0x00599C40 VectorFrontOrNull
template ECBase::ECString *__fastcall GraphicsStructures::VectorFrontOrNull<ECBase::ECString>(
    ECBase::ECDynArray<ECBase::ECString> *);

typedef WStringMap<Gff4::FlatRef> FlatRefMap;

typedef FlatRefMap::Map::_Mybase FlatRefTree;

namespace
{
struct FlatRefMapKeyAccess : FlatRefTree
{
    using FlatRefTree::_Key;
};

} // namespace
// The checked lower_bound iterator is built inline from the tree's node search.
// FUNCTION: 0x00599C90 std::_Tree::_Lbound
template __declspec(noinline) FlatRefTree::_Nodeptr FlatRefTree::_Lbound(const FlatRefTree::key_type &) const;

template <> Gff4::FlatRef &FlatRefMap::operator[](const ECBase::ECString &key);

// FUNCTION: 0x00599DB0 ECBase::ECDynArray<enum GraphicsStructures::XMLNodeType>::Back
// FUNCTION: 0x00599E80
int GraphicsStructures::XMLToGff4Converter::GetCurrentNodeType()
{
    return nodeStack.Back();
}

// From src/Rendering/0x00599E90_GraphicsStructures_StreamData_StreamData.cpp
// FUNCTION: 0x00599E90
GraphicsStructures::StreamData::~StreamData()
{
}

// FUNCTION: 0x00599F00
void GraphicsStructures::XMLToGff4Converter::PopNodeType()
{
    nodeStack.pop_back();
}

// FUNCTION: 0x0059A2E0
void GraphicsStructures::XMLToGff4Converter::ReadXMLBoundingBox(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    Math::Vector4f hi;
    hi.x = 0.0f;
    hi.y = 0.0f;
    hi.z = 0.0f;
    hi.w = 1.0f;
    Math::Vector4f lo;
    lo.w = 1.0f;
    lo.x = 0.0f;
    lo.y = 0.0f;
    lo.z = 0.0f;
    WideStringStream stream;
    stream.ResetWideStringStream(xmlNode->GetText());
    ReadVector4FromStream(&stream, &hi.x);
    ReadVector4FromStream(&stream, &lo.x);
    flatRef->SetVector4Field((Gff4::FieldRef *)flatRef->GetTemplateView().FindFieldById(0x17a6), &hi.x);
    flatRef->SetVector4Field((Gff4::FieldRef *)flatRef->GetTemplateView().FindFieldById(0x17a7), &lo.x);
}

// FUNCTION: 0x0059A400
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointD6(XML_Document_Node *xmlNode, Gff4::FlatRef *ref)
{
    ECBase::ECString text;

    text = xmlNode->GetAttribute(L"DriveAngVel", g_emptyString);
    Vector3f driveAngVel;
    if (text.empty())
        driveAngVel.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &driveAngVel.x);

    text = xmlNode->GetAttribute(L"DriveLinVel", g_emptyString);
    Vector3f driveLinVel;
    if (text.empty())
        driveLinVel.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &driveLinVel.x);

    text = xmlNode->GetAttribute(L"DriveOrientation", g_emptyString);
    Vec4 driveOrientation(0.0f, 0.0f, 0.0f, 1.0f);
    if (text.empty())
    {
        driveOrientation.x = 0.0f;
        driveOrientation.y = 0.0f;
        driveOrientation.z = 0.0f;
        driveOrientation.w = 1.0f;
    }
    else
    {
        ParseVector4Text(text, &driveOrientation.x);
    }

    text = xmlNode->GetAttribute(L"DrivePos", g_emptyString);
    Vector3f drivePos;
    if (text.empty())
        drivePos.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &drivePos.x);

    text = xmlNode->GetAttribute(L"GearRatio", g_emptyString);
    float gearRatio = text.empty() ? 1.0f : text.WideToFloat();

    text = xmlNode->GetAttribute(L"LinearLimit", g_emptyString);
    Vec4 linearLimit(0.0f, 0.0f, 0.0f, 1.0f);
    if (text.empty())
        memcpy(&linearLimit, GetZeroVector4(), sizeof(linearLimit));
    else
        ParseVector4Text(text, &linearLimit.x);

    text = xmlNode->GetAttribute(L"ProjectionAngle", g_emptyString);
    float projAngle = text.empty() ? 0.08726640045642853f : text.WideToFloat();

    text = xmlNode->GetAttribute(L"ProjectionDistance", g_emptyString);
    float projDist = text.empty() ? 0.10000000149011612f : text.WideToFloat();

    text = xmlNode->GetAttribute(L"SlerpDrive", g_emptyString);
    JointDrive slerpDrive = DefaultJointDrive();
    if (text.empty())
        slerpDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &slerpDrive);

    text = xmlNode->GetAttribute(L"Swing1Limit", g_emptyString);
    Vec4 swing1Limit(0.0f, 0.0f, 0.0f, 1.0f);
    if (text.empty())
        memcpy(&swing1Limit, GetZeroVector4(), sizeof(swing1Limit));
    else
        ParseVector4Text(text, &swing1Limit.x);

    text = xmlNode->GetAttribute(L"Swing1Motion", g_emptyString);
    unsigned int swing1Motion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"Swing2Limit", g_emptyString);
    Vec4 swing2Limit(0.0f, 0.0f, 0.0f, 1.0f);
    if (text.empty())
        memcpy(&swing2Limit, GetZeroVector4(), sizeof(swing2Limit));
    else
        ParseVector4Text(text, &swing2Limit.x);

    text = xmlNode->GetAttribute(L"Swing2Motion", g_emptyString);
    unsigned int swing2Motion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"SwingDrive", g_emptyString);
    JointDrive swingDrive = DefaultJointDrive();
    if (text.empty())
        swingDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &swingDrive);

    text = xmlNode->GetAttribute(L"TwistDrive", g_emptyString);
    JointDrive twistDrive = DefaultJointDrive();
    if (text.empty())
        twistDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &twistDrive);

    text = xmlNode->GetAttribute(L"TwistMotion", g_emptyString);
    unsigned int twistMotion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"XMotion", g_emptyString);
    unsigned int xMotion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"YMotion", g_emptyString);
    unsigned int yMotion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"ZMotion", g_emptyString);
    unsigned int zMotion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"XDrive", g_emptyString);
    JointDrive xDrive = DefaultJointDrive();
    if (text.empty())
        xDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &xDrive);

    text = xmlNode->GetAttribute(L"YDrive", g_emptyString);
    JointDrive yDrive = DefaultJointDrive();
    if (text.empty())
        yDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &yDrive);

    text = xmlNode->GetAttribute(L"ZDrive", g_emptyString);
    JointDrive zDrive = DefaultJointDrive();
    if (text.empty())
        zDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &zDrive);

    Vec4 twistLow(0.0f, 0.0f, 0.0f, 1.0f);
    Vec4 twistHigh(0.0f, 0.0f, 0.0f, 1.0f);
    WideStringStream stream;
    stream.ResetWideStringStream(xmlNode->GetAttribute(L"TwistLimit", g_emptyString));
    ReadVector4FromStream(&stream, &twistLow.x);
    ReadVector4FromStream(&stream, &twistHigh.x);

    int projMode = 0;
    int projectionInput = xmlNode->GetAttribute(L"ProjectionMode", g_emptyString).WideToLong();
    switch (projectionInput)
    {
    case 0:
        projMode = 0;
        break;
    case 1:
        projMode = 1;
        break;
    }

    int d6Flags = 0;
    int flagsInput = xmlNode->GetAttribute(L"D6Flags", g_emptyString).WideToLong();
    switch (flagsInput)
    {
    case 1:
        d6Flags = 1;
        break;
    case 2:
        d6Flags = 2;
        break;
    }

    SetDwordRefById(ref, 0x17eb, xMotion);
    SetDwordRefById(ref, 0x17ec, yMotion);
    SetDwordRefById(ref, 0x17ed, zMotion);
    SetDwordRefById(ref, 0x17ee, swing1Motion);
    Gff4::TemplateView swingView;
    ref->SetDwordField(ref->GetTemplateView(&swingView)->FindFieldById(0x17ef), &swing2Motion);
    SetDwordRefById(ref, 0x17f0, twistMotion);

    WriteJointLimit(ref, 0x17f1, linearLimit);
    WriteJointLimit(ref, 0x17f2, swing1Limit);
    WriteJointLimit(ref, 0x17f3, swing2Limit);
    WriteJointLimit(ref, 0x17f4, twistLow);
    WriteJointLimit(ref, 0x17f5, twistHigh);
    ref->SetFloat4Field(ref->GetTemplateView().FindFieldById(0x17f6), &driveOrientation.x);
    WriteJointDrive(ref, 0x17f7, xDrive);
    WriteJointDrive(ref, 0x17fb, yDrive);
    WriteJointDrive(ref, 0x17ff, zDrive);
    WriteJointDrive(ref, 0x1803, swingDrive);
    WriteJointDrive(ref, 0x1807, twistDrive);
    WriteJointDrive(ref, 0x180b, slerpDrive);

    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x180f), &drivePos.x);
    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x1810), &driveLinVel.x);
    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x1811), &driveAngVel.x);

    SetFloatById(ref, 0x1812, projDist);
    SetFloatById(ref, 0x1813, projAngle);
    SetFloatById(ref, 0x1814, gearRatio);

    SetDwordRefById(ref, 0x1815, static_cast<unsigned int>(projMode));
    SetDwordRefById(ref, 0x1816, static_cast<unsigned int>(d6Flags));
}

// FUNCTION: 0x0059BB60
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointPulley(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    ECBase::ECString text;
    text = node->GetAttribute(L"Distance", g_emptyString);
    float distance = text.empty() ? 0.0f : text.WideToFloat();

    text = node->GetAttribute(L"Pulley1", g_emptyString);
    Vector3f pulley1;
    if (text.empty())
        pulley1.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &pulley1.x);

    text = node->GetAttribute(L"Pulley2", g_emptyString);
    Vector3f pulley2;
    if (text.empty())
        pulley2.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &pulley2.x);

    text = node->GetAttribute(L"Ratio", g_emptyString);
    float ratio = text.empty() ? 1.0f : text.WideToFloat();
    text = node->GetAttribute(L"Stiffness", g_emptyString);
    float stiffness = text.empty() ? 1.0f : text.WideToFloat();

    unsigned char motorFlag = 0;
    float limit = g_jointLimitInfinity;
    float force = 0.0f;
    WideStringStream motor;
    motor.ResetWideStringStream(node->GetAttribute(L"Motor", g_emptyString));
    ReadFloatFromStream(&motor.stream, &limit);
    ReadFloatFromStream(&motor.stream, &force);
    ReadByteFromStream(motor.stream, motorFlag);

    {
        unsigned int flags = 0;
        unsigned int bits = node->GetAttribute(L"PulleyFlags", g_emptyString).WideToLong();
        if (bits & 1)
            flags = 1;
        if (bits & 2)
            flags |= 2;

        ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x17e2), &pulley1.x);
        ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x17e3), &pulley2.x);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e4), &distance);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e5), &stiffness);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e6), &ratio);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e7), &limit);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e8), &force);
        unsigned char motorOn = motorFlag != 0;
        ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17e9), &motorOn);
        ref->SetDwordField(ref->GetTemplateView().FindFieldById(0x17ea), &flags);
    }
}

static __forceinline void SetDwordVal(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteVal(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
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
            spring.v = Vector3f::Zero().simd;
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
        v.jointSpring.v = Vector3f::Zero().simd;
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
        v.swingSpring.v = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &v.swingSpring.x);
    text = node->GetAttribute(L"TwistSpring", g_emptyString);
    v.twistSpring.x = 0.0f;
    v.twistSpring.y = 0.0f;
    v.twistSpring.z = 0.0f;
    if (text.empty())
        v.twistSpring.v = Vector3f::Zero().simd;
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

// FUNCTION: 0x0059D180
template <> Gff4::FlatRef &FlatRefMap::operator[](const ECBase::ECString &key)
{
    Map::iterator where = map.lower_bound(key);
    if (where == map.end() || map.key_comp()(key, FlatRefMapKeyAccess::_Key(where._Mynode())))
    {
        Gff4::FlatRef value;
        value.file = 0;
        where = map.insert(where, Map::value_type(key, value));
    }
    return where->second;
}

static __forceinline void SetBoolById(Gff4::FlatRef *out, unsigned int id, bool value)
{
    unsigned char byte = value;
    out->SetByteField(out->GetTemplateView().FindFieldById(id), &byte);
}

static __forceinline void SetDwordById(Gff4::FlatRef *out, unsigned int id, unsigned int value)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), &value);
}

// FUNCTION: 0x0059D260 ECBase::ECDynArray<GraphicsStructures::StreamData *>::DeleteAll
template __declspec(noinline) void ECBase::ECDynArray<GraphicsStructures::StreamData *>::DeleteAll(bool);

// FUNCTION: 0x0059D380
void GraphicsStructures::XMLToGff4Converter::PushNodeType(const ECBase::ECString &name)
{
    XMLNodeType type = static_cast<XMLNodeType>(ParseNodeType(name));
    nodeStack.push_back(type);
}

// FUNCTION: 0x0059D3B0 WStringMap<Gff4::FlatRef>::WStringMap
// The default value is cleared before it is assigned (FlatRef's own constructor leaves it alone).
template <> __declspec(noinline) WStringMap<Gff4::FlatRef>::WStringMap(Gff4::FlatRef v)
{
    defaultValue.file = 0;
    defaultValue = v;
}

// From src/Resources/0x0059D440_Gff4_FlatFile_AppendUIntArray.cpp
// FUNCTION: 0x0059D440
int Gff4::FlatFile::AppendUIntArray(unsigned int count, unsigned int *data)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000004));
    return r;
}

// From src/Resources/0x0059D4A0_Gff4_FlatFile_AppendUShortArray.cpp
// FUNCTION: 0x0059D4A0
int Gff4::FlatFile::AppendUShortArray(unsigned int count, const void *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(2, 2, src, true, count);
    refs.insert(RefMap::value_type(r, 0x80000002));
    return r;
}

// The spawn-volume stream calls these ECDynArray accessors out of line.
template __declspec(noinline) float *ECBase::ECDynArray<float>::Begin();

template __declspec(noinline) float *ECBase::ECDynArray<float>::End();

static __forceinline Gff4::Field *FindSpawnField(Gff4::FlatRef *ref, unsigned int id)
{
    Gff4::TemplateView view;
    return ref->GetTemplateView(&view)->FindFieldById(id);
}

// From src/Resources/0x0059D500_Gff4_FlatFile_AppendVector4Array.cpp
// FUNCTION: 0x0059D500
int Gff4::FlatFile::AppendVector4Array(unsigned int count, const void *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(0x10, 0x10, src, true, count);
    refs.insert(RefMap::value_type(r, 0x8000000a));
    return r;
}

static __forceinline unsigned int AppendSpawnVectors(Gff4::FlatFile *file,
                                                     GraphicsStructures::Array<Math::Vector4f> &vectors)
{
    return file->AppendVector4Array(vectors.size, &vectors[0]);
}

// FUNCTION: 0x0059D560
void GraphicsStructures::XMLToGff4Converter::StoreSpawnVolumeData(StreamData *stream, Gff4::FlatRef *dstRef)
{
    unsigned char b;
    unsigned int d;
    if (stream->kind == 1)
    {
        if (stream->indexType == 0 && (stream->primitiveType == 0 || stream->count - (stream->count / 3) * 3 == 0))
        {
            b = 1;
            dstRef->SetByteField(FindSpawnField(dstRef, 0x1818), &b);
            d = stream->indexType;
            dstRef->SetDwordField(FindSpawnField(dstRef, 0x1819), &d);
            d = stream->count;
            dstRef->SetDwordField(FindSpawnField(dstRef, 0x181d), &d);
            d = stream->primitiveType;
            dstRef->SetDwordField(FindSpawnField(dstRef, 0x181e), &d);

            unsigned short *src = stream->indices.GetOrDefault(0);
            unsigned int count = stream->count;
            Gff4::FlatFile *file = dstRef->file;
            unsigned int off = file->AppendUShortArray(count, src);
            dstRef->SetOffsetField(FindSpawnField(dstRef, 8), off);
            return;
        }
    }
    else if (stream->kind == 2 && (stream->elementType == 2 || stream->count - (stream->count / 3) * 3 == 0))
    {
        b = 0;
        dstRef->SetByteField(FindSpawnField(dstRef, 0x1818), &b);
        d = stream->semantic;
        dstRef->SetDwordField(FindSpawnField(dstRef, 0x1817), &d);
        d = stream->elementType;
        dstRef->SetDwordField(FindSpawnField(dstRef, 0x1819), &d);
        d = stream->count;
        dstRef->SetDwordField(FindSpawnField(dstRef, 0x181d), &d);
        b = stream->instance;
        dstRef->SetByteField(FindSpawnField(dstRef, 0x181c), &b);
        b = stream->looping;
        dstRef->SetByteField(FindSpawnField(dstRef, 0x181b), &b);
        d = stream->frequency;
        dstRef->SetDwordField(FindSpawnField(dstRef, 0x181f), &d);

        Array<Math::Vector4f> arr(0);
        // The scalar stream stores a contiguous sequence of XYZ triples.
        const float *p = stream->points.Begin();
        if (p != stream->points.End())
        {
            do
            {
                Math::Vector4f v;
                v.x = p[0];
                v.y = p[1];
                v.z = p[2];
                arr.PushBack(v);
                p += 3;
            } while (p != stream->points.End());
        }
        unsigned int off = AppendSpawnVectors(dstRef->file, arr);
        dstRef->SetOffsetField(FindSpawnField(dstRef, 0x10), off);
    }
}

// FUNCTION: 0x0059D8F0
void GraphicsStructures::XMLToGff4Converter::ReadPHYMeshShape(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString value;
    unsigned int heightAxis;
    float heightExtent;
    {
        unsigned int meshFlags;
        value = xmlNode->GetAttribute(L"HeightAxis", g_emptyString);
        if (value.length() == 0)
            heightAxis = 0;
        else
            heightAxis = value.WideToLong();
        value = xmlNode->GetAttribute(L"HeightExtent", g_emptyString);
        if (value.length() == 0)
            heightExtent = 0.0f;
        else
            heightExtent = value.WideToFloat();
        meshFlags = 0;
        if (xmlNode->GetAttribute(L"MeshFlags", g_emptyString).EqualsNoCase(L"SSC"))
            meshFlags = 1;
        flatRef->SetDwordField(flatRef->GetTemplateView().FindFieldById(0x17ba), &meshFlags);
        flatRef->SetDwordField(flatRef->GetTemplateView().FindFieldById(0x17bb), &heightAxis);
        flatRef->SetFloatField(flatRef->GetTemplateView().FindFieldById(0x17bc), &heightExtent);
    }
    if (f9d && f9c)
    {
        Physics::MemoryStream *s = CookPHYMeshShape(&v05c, &v06c, false, heightAxis, heightExtent);
        if (s != 0)
        {
            Physics::MemoryReadStream buf = s->MakeReadStream();
            Gff4::FlatFile *file = flatRef->file;
            unsigned int offset = file->AppendByteArray(buf.length, buf.data);
            flatRef->SetOffsetFieldById(0x17bd, offset);
            delete s;
        }
    }
    v05c.clear();
    v06c.clear();
    f9c = false;
    f9d = false;
}

namespace
{
struct StringListRegistration
{
    typedef Gff4::FlatFile::RefMap RefMap;
    RefMap::value_type entry;
    RefMap::Cursor result;

    __forceinline StringListRegistration(RefMap &refs, unsigned int offset)
        : entry(offset, 0x8000000e), result(refs.insert(entry))
    {
    }
};

typedef char StringListRegistrationStorageCheck[sizeof(StringListRegistration) >= sizeof(Gff4::FlatRef) &&
                                                        __alignof(StringListRegistration) >= __alignof(Gff4::FlatRef) &&
                                                        __has_trivial_destructor(StringListRegistration)
                                                    ? 1
                                                    : -1];

} // namespace
// FUNCTION: 0x0059DBB0
void GraphicsStructures::XMLToGff4Converter::StorePHYMeshShapeCookedData(XML_Document_Node *xmlNode,
                                                                         Gff4::FlatRef *flatRef)
{
    if (f9d && f9c)
    {
        Physics::MemoryStream *s = CookPHYMeshShape(&v05c, &v06c, true, 0, 0.0f);
        if (s)
        {
            Physics::MemoryReadStream rs = s->MakeReadStream();
            Gff4::FlatFile *file = flatRef->file;
            unsigned int offset = file->AppendByteArray(rs.length, rs.data);
            flatRef->SetOffsetFieldById(0x17bd, offset);
            delete s;
        }
    }
    v05c.clear();
    v06c.clear();
    f9c = false;
    f9d = false;
}

// Keep the StreamData vector's push_back out of line as in the executable.
template __declspec(noinline) void std::vector<GraphicsStructures::StreamData *>::push_back(
    GraphicsStructures::StreamData *const &);

// FUNCTION: 0x0059DCD0
int Gff4::FlatFile::CreateStringList(unsigned int count, const ECBase::ECString *strings)
{
    if (count == 0)
        return -1;
    int offset = AppendData(4, 4, 0, true, count);
    StringListRegistration registration(refs, offset);
    if (strings)
    {
        // The insertion result is discarded. Reuse its stack storage for the list reference.
        FlatRef &ref = *::new (&registration) FlatRef;
        ref.file = this;
        ref.offset = offset;
        for (unsigned int index = 0; index < count; ++index)
            ref.SetStringElement(index, const_cast<wchar_t *>(strings[index].c_str()));
    }
    return offset;
}

// FUNCTION: 0x0059DD60
void GraphicsStructures::XMLToGff4Converter::ReadXMLData(void *node, void *out)
{
    StreamData *stream = ReadXMLStreamData(node);
    if (stream != 0)
    {
        PopNodeType();
        if (GetCurrentNodeType() == 10)
        {
            StoreSpawnVolumeData(stream, static_cast<Gff4::FlatRef *>(out));
            delete stream;
        }
        else
        {
            v0a8.push_back(stream);
        }
        PushNodeType(ECBase::ECString(L"Data"));
    }
}

// FUNCTION: 0x0059DE20
void GraphicsStructures::XMLToGff4Converter::ReadXMLModelHierarchy(XML_Document_Node *node, Gff4::FlatRef *out,
                                                                   bool flag)
{
    out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    if (flag)
    {
        out->SetStringField(0x1775, &node->GetAttribute(L"ModelDataName", g_emptyString));
        ECBase::ECDynArray<ECBase::ECString> meshes(0);
        WideStringStream stream;
        ECBase::ECString word;
        stream.ResetWideStringStream(node->GetAttribute(L"ReferencedMeshes", g_emptyString));
        while (stream.AtEnd() != true)
        {
            word.ReadFrom(stream.stream);
            meshes.push_back(word);
        }
        unsigned int count = meshes.size();
        Gff4::FlatFile *file = out->file;
        unsigned int list = file->CreateStringList(count, VectorFrontOrNull(&meshes));
        SetOffset_59DE20(out, 0x18a2, list);
        out->SetStringField(0x1868, &node->GetAttribute(L"FXActorName", g_emptyString));
        SetDword_59DE20(out, 0x1870, boneIndexCount);
        if (GetAttr(node, "UseRemoteMaterial", L"0").WideToLong() != 0)
        {
            Vector3f xyz(0.0f, 0.0f, 0.0f);
            ParseVector3Text(GetAttr(node, L"RemoteMaterialTintColor", L"1 1 1 1"), &xyz.x);
            SetVector_59DE20(out, 0x18bc, Math::Vector4f(xyz.x, xyz.y, xyz.z, 1.0f));
            out->SetStringField(0x18b7, &node->GetAttribute(L"RemoteMaterialDecalName", g_emptyString));
            SetFloat_59DE20(out, 0x18b8, GetAttr(node, L"RemoteMaterialFresnelFalloff", L"0").WideToFloat());
            SetByte_59DE20(out, 0x18b9, GetAttr(node, L"RemoteMaterialInvertFresnel", L"0").WideToLong() != 0);
            SetFloat_59DE20(out, 0x18bb, GetAttr(node, L"RemoteMaterialAlpha", L"1").WideToFloat());
        }
        ECBase::ECString presim(node->GetAttribute(L"PreSimulateTime", g_emptyString));
        if (presim.length())
            SetFloat_59DE20(out, 0x18bd, presim.WideToFloat());
        {
            unsigned int index = 0;
            WStringMap<Gff4::FlatRef>::Iterator it;
            for (l0d4.Begin(it); it.valid; l0d4.Next(it), ++index)
                SetDword_59DE20(const_cast<Gff4::FlatRef *>(&l0d4.Value(it)), 0x1882, index);
            SetDword_59DE20(out, 0x1883, index);
        }
    }
}

// FUNCTION: 0x0059E5F0
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeMesh(XML_Document_Node *node, Gff4::FlatRef *out, bool flag)
{
    out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    if (!flag)
        return;
    ECBase::ECString *bones = &node->GetAttribute(L"BonesUsed", g_emptyString);
    if (!bones->empty())
    {
        wchar_t *cursor = const_cast<wchar_t *>(bones->c_str());
        ECBase::ECDynArray<long> values(0);
        while (*cursor)
        {
            long v = wcstol(cursor, &cursor, 10);
            values.push_back(v);
        }
        unsigned int offset = out->file->AppendUIntArray(
            values.size(), values.size() > 0 ? reinterpret_cast<unsigned int *>(&*values.begin()) : 0);
        out->SetOffsetField(out->GetTemplateView().FindFieldById(0x186f), offset);
    }
    ECBase::ECString mesh(node->GetAttribute(L"MeshName", g_emptyString));
    if (mesh.length() > 0)
        out->SetStringField(0x18a3, &mesh);
    out->SetStringField(0x1776, &node->GetAttribute(L"MeshGroupName", g_emptyString));
    out->SetStringField(0x1774, &node->GetAttribute(L"ID", g_emptyString));
    out->SetStringField(0x1771, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(0x1772, &node->GetAttribute(L"MaterialLibrary", g_emptyString));
    out->SetByteFieldById(0x1820, GetAttr_g7(node, L"CastRuntimeShadow", "1").WideToLongSigned() != 0);
    out->SetByteFieldById(0x1821, GetAttr_g7(node, L"CastBakedShadow", "1").WideToLongSigned() != 0);
    out->SetByteFieldById(0x18a0, GetAttr_g7(node, L"ReceiveRuntimeShadow", "1").WideToLongSigned() != 0);
    out->SetByteFieldById(0x189d, GetAttr_g7(node, L"ReceiveBakedShadow", "1").WideToLongSigned() != 0);
    out->SetByteFieldById(0x1831, node->GetAttribute(L"CutAway", g_emptyString).WideToLongSigned() != 0);
    out->SetByteFieldById(0x1832, node->GetAttribute(L"PunchThrough", g_emptyString).WideToLongSigned() != 0);
    out->SetByteFieldById(0x18c4, node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0);
    out->SetByteFieldById(0x18ca, node->GetAttribute(L"DefaultHidden", g_emptyString).WideToLongSigned() != 0);
    bool value = GetAttr_g7(node, L"IsVFXMesh", L"0").WideToLongSigned() != 0;
    if (value > 0)
    {
        float color[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        ParseVector4Text(GetAttr_g7(node, L"MaterialColor", "1 1 1 1"), color);
        out->SetDword4Field(out->GetTemplateView().FindFieldById(0x18bf), (unsigned int *)color);
    }
    out->SetByteField(out->GetTemplateView().FindFieldById(0x18be), (const unsigned char *)&value);
}

// FUNCTION: 0x0059EEC0
void GraphicsStructures::XMLToGff4Converter::ReadXMLNode(XML_Document_Node *node, Gff4::FlatRef *out, bool flag)
{
    out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    ECBase::ECString material(node->GetAttribute(L"SoundMaterialType", g_emptyString));
    unsigned char value = (unsigned char)material.WideToLong();
    SetByte_g7(out, 0x18ba, &value);
    if (flag)
    {
        ECBase::ECString *indexAttr = &node->GetAttribute(L"Index", g_emptyString);
        ECBase::ECString *boneAttr = &node->GetAttribute(L"BoneIndex", g_emptyString);
        unsigned int idx;
        if (indexAttr->size() != 0 ? (idx = -1, true) : (idx = -1, false))
        {
            idx = indexAttr->WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= boneIndexCount)
                n = boneIndexCount;
            boneIndexCount = n;
        }
        if (boneAttr->size() != 0)
        {
            idx = boneAttr->WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= boneIndexCount)
                n = boneIndexCount;
            boneIndexCount = n;
        }
        SetDword_g7(out, 0x186e, &idx);
    }
}

// FUNCTION: 0x0059F100
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeWeapontrail(XML_Document_Node *node, Gff4::FlatRef *out)
{
    out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(6001, &node->GetAttribute(L"MaterialObject", g_emptyString));
    {
        union {
            float v;
            bool b;
        } value;
        SetFloat_g7(out, 0x1894, &(value.v = node->GetAttribute(L"SegmentLength", g_emptyString).WideToFloat()));
    }
    {
        union {
            float v;
            bool b;
        } value;
        SetFloat_g7(out, 0x1895, &(value.v = node->GetAttribute(L"Duration", g_emptyString).WideToFloat()));
    }
    {
        Gff4::TemplateView tv;
        union {
            float v;
            bool b;
        } value;
        out->SetByteField(
            ((Gff4::TemplateView *)out->GetTemplateView(&tv))->FindFieldById(0x18c4),
            (const unsigned char *)&(
                value.b = node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0));
    }
}

// FUNCTION: 0x0059F320
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeLight(XML_Document_Node *node, Gff4::FlatRef *out, bool flag)
{
    unsigned char b;
    {
        __declspec(align(16)) float colour[4];
        colour[0] = 0.0f;
        colour[1] = 0.0f;
        colour[2] = 0.0f;
        ParseVector3Text(node->GetAttribute(L"Color", g_emptyString), colour);
        float v[4];
        v[0] = colour[0];
        v[1] = colour[1];
        v[2] = colour[2];
        v[3] = 1.0f;
        out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
        ECBase::ECString *idStr = &node->GetAttribute(L"ID", g_emptyString);
        if (idStr->size() != 0)
        {
            unsigned int id = idStr->WideToLongSigned();
            SetDword_g7(out, 0x1774, &id);
        }
        out->SetDword4Field(out->GetTemplateView().FindFieldById(0x1777), (const unsigned int *)v);
    }
    {
        float f;
        SetFloat_g7(out, 0x1778, &(f = node->GetAttribute(L"Radius", g_emptyString).WideToFloat()));
    }
    {
        float f;
        SetFloat_g7(out, 0x1869, &(f = node->GetAttribute(L"IntensityVariation", g_emptyString).WideToFloat()));
    }
    {
        float f;
        SetFloat_g7(out, 0x186a, &(f = node->GetAttribute(L"IntensityPeriod", g_emptyString).WideToFloat()));
    }
    {
        float f;
        SetFloat_g7(out, 0x186b, &(f = node->GetAttribute(L"IntensityPeriodDelta", g_emptyString).WideToFloat()));
    }
    SetByte_g7(out, 0x1779,
               &(b = flag ? true : node->GetAttribute(L"IsStatic", g_emptyString).WideToLongSigned() != 0));
    SetByte_g7(out, 0x1898,
               &(b = (unsigned char)node->GetAttribute(L"AffectsDomain", g_emptyString).WideToLongSigned()));
    SetByte_g7(out, 0x18c4, &(b = node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0));
    SetByte_g7(out, 0x18c9, &(b = (unsigned char)node->GetAttribute(L"Version", g_emptyString).WideToLongSigned()));
    ECBase::ECString *occ = &node->GetAttribute(L"CanBeOccluded", g_emptyString);
    if (occ->size() == 0)
    {
        b = 0;
        SetByte_g7(out, 0x18c3, &b);
    }
    else
    {
        b = occ->WideToLongSigned() != 0;
        SetByte_g7(out, 0x18c3, &b);
    }
}

// FUNCTION: 0x0059F8D0
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeAmbientLight(XML_Document_Node *node, Gff4::FlatRef *out)
{
    __declspec(align(16)) float color[4];
    color[0] = 0.0f;
    color[1] = 0.0f;
    color[2] = 0.0f;
    ParseVector3Text(node->GetAttribute(L"Color", g_emptyString), color);
    float v4[4];
    v4[0] = color[0];
    v4[1] = color[1];
    v4[2] = color[2];
    v4[3] = 1.0f;
    out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    out->SetDword4Field(out->GetTemplateView().FindFieldById(0x177a), (const unsigned int *)v4);
    unsigned char tint;
    SetByte_g7(out, 0x18c4, &(tint = node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0));
}

// FUNCTION: 0x0059FA80
void GraphicsStructures::XMLToGff4Converter::ReadXMLReflectionMap(XML_Document_Node *node, Gff4::FlatRef *out)
{
    out->SetStringField(0xc20, &node->GetAttribute("ResName", g_emptyString));
}

// FUNCTION: 0x0059FB00
void GraphicsStructures::XMLToGff4Converter::ReadXMLIrradianceMap(XML_Document_Node *node, Gff4::FlatRef *out)
{
    __declspec(align(16)) float mtx[16];
    out->SetStringField(0x186d, &node->GetAttribute("ResName", g_emptyString));
    ParseMatrix4Text(GetAttr_g7(node, L"MatrixRed", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"), mtx);
    out->SetFloat16Field((unsigned int)out->GetTemplateView().FindFieldById(0x18c0), mtx);
    ParseMatrix4Text(GetAttr_g7(node, L"MatrixGreen", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"), mtx);
    out->SetFloat16Field((unsigned int)out->GetTemplateView().FindFieldById(0x18c1), mtx);
    ParseMatrix4Text(GetAttr_g7(node, L"MatrixBlue", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"), mtx);
    out->SetFloat16Field((unsigned int)out->GetTemplateView().FindFieldById(0x18c2), mtx);
}

static __forceinline void SetByteById_g8(Gff4::FlatRef *out, unsigned int id, unsigned char value)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), &value);
}

// The attribute name and default are by-reference temporaries of a derived string.
struct NodeText_g8 : ECBase::ECString
{
    __forceinline NodeText_g8(const wchar_t *s) : ECBase::ECString(s)
    {
    }
    __forceinline NodeText_g8(const char *s) : ECBase::ECString(s)
    {
    }
    ~NodeText_g8()
    {
    }
};

// FUNCTION: 0x0059FD70
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeEmitter(XML_Document_Node *node, Gff4::FlatRef *out)
{
    unsigned char b;
    union {
        float f;
        unsigned int u;
        unsigned int cols;
    };
    float spawnSpread[2];
    float movementSpread[2];
    ParseFloatsText(node->GetAttribute(L"SpawnSpread", g_emptyString), 2, &spawnSpread[0]);
    ParseFloatsText(node->GetAttribute(L"MovementSpread", g_emptyString), 2, &movementSpread[0]);

    out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(0x1771, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(0x1772, &node->GetAttribute(L"MaterialLibrary", g_emptyString));

    SetFloatVal(out, 0x177b, &(f = node->GetAttribute(L"Birthrate", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x177c, &(f = node->GetAttribute(L"BirthrateRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x177d, &(f = node->GetAttribute(L"Life", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x177e, &(f = node->GetAttribute(L"LifeRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x177f, &(f = node->GetAttribute(L"ScaleRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1780, &(f = node->GetAttribute(L"InitialSpeed", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1781, &(f = node->GetAttribute(L"InitialSpeedRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1782, &(f = node->GetAttribute(L"Acceleration", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x178f, &(f = node->GetAttribute(L"GravityMultiplier", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x189b, &(f = node->GetAttribute(L"InitialRotation", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x189c, &(f = node->GetAttribute(L"InitialRotationRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1783, &(f = node->GetAttribute(L"InitialRotationSpeed", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1784, &(f = node->GetAttribute(L"InitialRotationSpeedRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1785, &(f = node->GetAttribute(L"RotationalAcceleration", g_emptyString).WideToFloat()));

    out->SetFloatField(out->GetTemplateView().FindFieldById(0x1787), &spawnSpread[0]);
    out->SetFloatField(out->GetTemplateView().FindFieldById(0x1788), &spawnSpread[1]);
    out->SetFloatField(out->GetTemplateView().FindFieldById(0x1789), &movementSpread[0]);
    out->SetFloatField(out->GetTemplateView().FindFieldById(0x178a), &movementSpread[1]);

    out->SetStringField(0x1828, &node->GetAttribute(L"TargetName", g_emptyString));
    SetFloatVal(out, 0x1829, &(f = node->GetAttribute(L"TargetAttraction", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x182a, &(f = node->GetAttribute(L"TargetRadius", g_emptyString).WideToFloat()));

    SetDwordVal(out, 0x1795,
                &(u = ParseOrientationBehavior(&node->GetAttribute(L"OrientationBehaviour", g_emptyString))));
    SetDwordVal(out, 0x1796,
                &(u = ParseParticleInheritance(&node->GetAttribute(L"ParticleInheritance", g_emptyString))));
    SetByteVal(out, 0x185a, &(b = (unsigned char)ParseEmitterType(&node->GetAttribute(L"EmitterType", g_emptyString))));

    SetByteVal(out, 0x178c,
               &(b = node->GetAttribute(L"BirthrateInParticlesPerMeter", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x178e,
               &(b = node->GetAttribute(L"ParticlesAffectedByWind", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1790, &(b = node->GetAttribute(L"ParticlesFollowPath", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1791, &(b = node->GetAttribute(L"LinkParticlesTogether", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1792, &(b = node->GetAttribute(L"UpdateOnlyWhenVisible", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1793,
               &(b = node->GetAttribute(L"EnableParticleCollisions", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1794,
               &(b = node->GetAttribute(L"InheritVelocityInsteadOfPosition", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x182b,
               &(b = node->GetAttribute(L"SpawnDirectionTracksTarget", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x182c,
               &(b = node->GetAttribute(L"KillParticleWhenTargetHit", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x185f, &(b = node->GetAttribute(L"PhysicsEmitter", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1863, &(b = node->GetAttribute(L"PhysicsObjectSpawn", g_emptyString).WideToLongSigned() != 0));

    SetFloatVal(out, 0x188a, &(f = node->GetAttribute(L"Bounciness", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x188b, &(f = node->GetAttribute(L"Friction", g_emptyString).WideToFloat()));
    out->SetStringField(0x188c, &node->GetAttribute(L"MeshParticleModel", g_emptyString));

    SetFloatVal(out, 0x1786, &(f = GetAttr(node, L"InvMovementSpreadUpdateDelay", L"1000").WideToFloat()));
    SetDwordVal(out, 0x18a4, &(u = GetAttr(node, L"UVDistributionSize", L"1").WideToLongSigned()));

    SetByteVal(out, 0x18a5, &(b = node->GetAttribute(L"IgnoreDistortion", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x18b1, &(b = node->GetAttribute(L"SplatEmitter", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x18b3, &(b = (unsigned char)node->GetAttribute(L"LOD", g_emptyString).WideToLongSigned()));

    Math::Vector4f axis(0.0f, 0.0f, 0.0f);
    ParseVector3Text(GetAttr(node, L"MeshParticleUpAxis", L"0 0 1"), &axis.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(0x189e), &axis.x);

    ParseVector3Text(GetAttr(node, L"MeshParticleRollAxis", L"1 0 0"), &axis.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(0x189f), &axis.x);

    Math::Vector4f worldAccel(0.0f, 0.0f, 0.0f);
    ParseVector3Text(GetAttr(node, L"WorldAxisAcceleration", L"0 0 0"), &worldAccel.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(0x1896), &worldAccel.x);

    SetByteVal(out, 0x189a,
               &(b = node->GetAttribute(L"ObjectSpaceAcceleration", g_emptyString).WideToLongSigned() != 0));

    Math::Vector4f colorMult(0.0f, 0.0f, 0.0f, 0.0f);
    ParseVector4Text(GetAttr(node, L"AgeMapColorMultiplier", "1 1 1 1"), &colorMult.x);
    out->SetDword4Field(out->GetTemplateView().FindFieldById(0x1887), (const unsigned int *)&colorMult.x);

    SetFloatVal(out, 0x1888, &(f = GetAttr(node, L"AgeMapScaleXMultiplier", "1").WideToFloat()));
    SetFloatVal(out, 0x1889, &(f = GetAttr(node, L"AgeMapScaleYMultiplier", "1").WideToFloat()));

    unsigned int rows = node->GetAttribute(L"FlipbookRows", g_emptyString).WideToLong();
    cols = node->GetAttribute(L"FlipbookColumns", g_emptyString).WideToLong();
    unsigned int flipType = ParseFlipbookType(&node->GetAttribute(L"FlipbookType", g_emptyString));

    if (rows > 255)
    {
        rows = 1;
    }
    if (cols > 255)
    {
        cols = 1;
    }
    _ReadWriteBarrier();
    if (flipType > 255)
    {
        flipType = 0;
    }
    if (rows == 1 && cols == 1 && flipType == 1)
    {
        flipType = 0;
    }

    float fps;
    SetFloatVal(out, 0x1824, &(fps = node->GetAttribute(L"FramesPerSecond", g_emptyString).WideToFloat()));
    SetByteVal(out, 0x182d, &(b = (unsigned char)flipType));
    SetByteVal(out, 0x1825, &(b = (unsigned char)rows));
    SetByteVal(out, 0x1826, &(b = (unsigned char)cols));
    SetByteVal(out, 0x1827, &(b = node->GetAttribute(L"RandomStartFrame", g_emptyString).WideToLong() != 0));
    out->SetStringField(0x18b5, &node->GetAttribute(L"UserParamName", g_emptyString));
    SetByteVal(out, 0x18c4, &(b = node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0));
}

// FUNCTION: 0x005A1960
void GraphicsStructures::XMLToGff4Converter::ReadXMLSplatParticle(XML_Document_Node *node, Gff4::FlatRef *out)
{
    unsigned char b;
    float color[4];
    color[0] = 0.0f;
    color[1] = 0.0f;
    color[2] = 0.0f;
    color[3] = 0.0f;
    ParseVector4Text(node->GetAttribute(NodeText_g8(L"AgeMapColorMultiplier"), NodeText_g8("1 1 1 1")), color);
    {
        float v;
        Gff4::TemplateView t;
        out->SetFloatField(out->GetTemplateView(&t)->FindFieldById(0x18a6),
                           &(v = node->GetAttribute(NodeText_g8(L"Width"), NodeText_g8(L"0")).WideToFloat()));
    }
    {
        float v;
        Gff4::TemplateView t;
        out->SetFloatField(out->GetTemplateView(&t)->FindFieldById(0x18a7),
                           &(v = node->GetAttribute(NodeText_g8(L"Height"), NodeText_g8(L"0")).WideToFloat()));
    }
    {
        unsigned int v;
        Gff4::TemplateView t;
        out->SetDwordField(out->GetTemplateView(&t)->FindFieldById(0x18a8),
                           &(v = node->GetAttribute(NodeText_g8(L"NumSamplesW"), NodeText_g8(L"0")).WideToLong()));
    }
    {
        unsigned int v;
        Gff4::TemplateView t;
        out->SetDwordField(out->GetTemplateView(&t)->FindFieldById(0x18a9),
                           &(v = node->GetAttribute(NodeText_g8(L"NumSamplesH"), NodeText_g8(L"0")).WideToLong()));
    }
    {
        float v;
        Gff4::TemplateView t;
        out->SetFloatField(
            out->GetTemplateView(&t)->FindFieldById(0x18aa),
            &(v = node->GetAttribute(NodeText_g8(L"OrientationRangeRadians"), NodeText_g8(L"0")).WideToFloat()));
    }
    {
        float v;
        Gff4::TemplateView t;
        out->SetFloatField(out->GetTemplateView(&t)->FindFieldById(0x18ab),
                           &(v = node->GetAttribute(NodeText_g8(L"Lifespan"), NodeText_g8(L"0")).WideToFloat()));
    }
    out->SetStringField(0x18b4, &node->GetAttribute(L"MaterialObject", g_emptyString));
    {
        Gff4::TemplateView t;
        out->SetDword4Field(out->GetTemplateView(&t)->FindFieldById(0x18c8), (const unsigned int *)color);
    }
    unsigned int flip = ParseFlipbookType(&node->GetAttribute(L"FlipbookType", g_emptyString));
    {
        Gff4::TemplateView t;
        b = (unsigned char)flip;
        out->SetByteField(out->GetTemplateView(&t)->FindFieldById(0x18ac), &b);
    }
    int rows = node->GetAttribute(L"FlipbookRows", g_emptyString).WideToLong();
    int cols = node->GetAttribute(L"FlipbookColumns", g_emptyString).WideToLong();
    {
        Gff4::TemplateView t;
        b = (unsigned char)rows;
        out->SetByteField(out->GetTemplateView(&t)->FindFieldById(0x18ae), &b);
    }
    {
        Gff4::TemplateView t;
        b = (unsigned char)cols;
        out->SetByteField(out->GetTemplateView(&t)->FindFieldById(0x18af), &b);
    }
    {
        float v;
        Gff4::TemplateView t;
        out->SetFloatField(out->GetTemplateView(&t)->FindFieldById(0x18ad),
                           &(v = node->GetAttribute(L"FramesPerSecond", g_emptyString).WideToFloat()));
    }
    {
        Gff4::TemplateView t;
        out->SetByteField(out->GetTemplateView(&t)->FindFieldById(0x18b0),
                          &(b = node->GetAttribute(L"RandomStartFrame", g_emptyString).WideToLong() != 0));
    }
    {
        Gff4::TemplateView t;
        out->SetByteField(out->GetTemplateView(&t)->FindFieldById(0x18c5),
                          &(b = node->GetAttribute(L"HoldLastFrame", g_emptyString).WideToLong() != 0));
    }
}

// FUNCTION: 0x005A20C0
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeEmitterGroup(XML_Document_Node *node, Gff4::FlatRef *out)
{
    XML_Document_Node *n = node;
    Gff4::FlatRef *ref = out;
    {
        ref->SetStringField(0x1770, (&n->GetAttribute(L"Name", g_emptyString)));
    }
    {
        ref->SetStringField(0x1771, (&n->GetAttribute(L"MaterialObject", g_emptyString)));
    }
}

// FUNCTION: 0x005A2190
void GraphicsStructures::XMLToGff4Converter::ReadXMLEmitterAttachment(XML_Document_Node *node, Gff4::FlatRef *out)
{
    SetDwordById(out, 0x1866, ParseEmitterAttachmentType(&node->GetAttribute(L"Type", g_emptyString)));
    out->SetStringField(0x1867, &node->GetAttribute(L"Name", g_emptyString));
    SetBoolById(out, 0x18c6, node->GetAttribute(L"SpawnOnSurface", g_emptyString).WideToLong() != 0);
    SetBoolById(out, 0x18c7, node->GetAttribute(L"UseNormalForVelocity", g_emptyString).WideToLong() != 0);
}

// FUNCTION: 0x005A2360
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeTerrain(XML_Document_Node *node, Gff4::FlatRef *out)
{
    XML_Document_Node *n = node;
    Gff4::FlatRef *f = out;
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

// FUNCTION: 0x005A24B0
void GraphicsStructures::XMLToGff4Converter::ReadXMLAttribute(XML_Document_Node *node, Gff4::FlatRef *out)
{
    {
        out->SetStringField(0x17a1, (&node->GetAttribute(L"AttributeName", g_emptyString)));
    }
    {
        out->SetStringField(0x17a2, (&node->GetAttribute(L"SourceName", g_emptyString)));
    }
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

// FUNCTION: 0x005A2740
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeCrustHierarchy(XML_Document_Node *xmlNode,
                                                                       Gff4::FlatRef *flatRef)
{
    flatRef->SetStringField(6000, &xmlNode->GetAttribute(L"Name", g_emptyString));
    SetByteById_g8(flatRef, 0x185b, (unsigned char)xmlNode->GetAttribute(L"HookID", g_emptyString).WideToLong());
}

static __forceinline void WriteClothFloat(Gff4::FlatRef *out, unsigned int field, const float &value)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(field), &value);
}

static __forceinline void WriteClothFlag(XML_Document_Node *node, Gff4::FlatRef *out, unsigned int field,
                                         const ECBase::ECString &name)
{
    out->SetByteFieldById(field, node->GetAttribute(name, g_emptyString).WideToLong() != 0);
}

static __forceinline void WriteClothSettings(GraphicsStructures::XMLToGff4Converter *self, XML_Document_Node *node,
                                             Gff4::FlatRef *out, ECBase::ECString &attr, const float &thickness,
                                             const float &density, const float &bendingStiffness,
                                             const float &stretchingStiffness, const float &dampingCoefficient,
                                             const float &friction, const float &pressure, const float &tearFactor,
                                             const float &collisionResponse, const float &attachmentResponse,
                                             const float &attachmentTearFactor, const unsigned int &solverIterations,
                                             const float &wakeUpCounter, float sleepLinearVelocity)
{
    Vector3f externalAcceleration;
    attr = node->GetAttribute(L"ExternalAcceleration", g_emptyString);
    if (!attr.empty())
    {
        self->ParseVector3Text(attr, &externalAcceleration.x);
    }

    out->SetStringField(0x1770, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(0x1774, &node->GetAttribute(L"ID", g_emptyString));
    out->SetStringField(0x1771, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(0x1772, &node->GetAttribute(L"MaterialLibrary", g_emptyString));

    WriteClothFlag(node, out, 0x1820, L"CastRuntimeShadow");

    WriteClothFloat(out, 0x1833, thickness);
    WriteClothFloat(out, 0x1834, density);
    WriteClothFloat(out, 0x1835, bendingStiffness);
    WriteClothFloat(out, 0x1836, stretchingStiffness);
    WriteClothFloat(out, 0x1837, dampingCoefficient);
    WriteClothFloat(out, 0x1838, friction);
    WriteClothFloat(out, 0x1839, pressure);
    WriteClothFloat(out, 0x183a, tearFactor);
    WriteClothFloat(out, 0x183b, collisionResponse);
    WriteClothFloat(out, 0x183c, attachmentResponse);
    WriteClothFloat(out, 0x183d, attachmentTearFactor);
    out->SetDwordField(out->GetTemplateView().FindFieldById(0x183e), &solverIterations);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(0x183f), &externalAcceleration.x);
    WriteClothFloat(out, 0x1840, wakeUpCounter);
    WriteClothFloat(out, 0x1841, sleepLinearVelocity);
}

// FUNCTION: 0x005A2830
void GraphicsStructures::XMLToGff4Converter::ReadXMLNamedNode(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    flatRef->SetStringField(6000, &xmlNode->GetAttribute(L"Name", g_emptyString));
}

// FUNCTION: 0x005A28B0
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeCloth(XML_Document_Node *node, Gff4::FlatRef *out)
{
    ECBase::ECString attr;

    attr = node->GetAttribute(L"Thickness", g_emptyString);
    float thickness = attr.empty() ? 0.01f : attr.WideToFloat();

    attr = node->GetAttribute(L"Density", g_emptyString);
    float density = attr.empty() ? 10.0f : attr.WideToFloat();

    attr = node->GetAttribute(L"BendingStiffness", g_emptyString);
    float bendingStiffness = attr.empty() ? 1.0f : attr.WideToFloat();

    attr = node->GetAttribute(L"StretchingStiffness", g_emptyString);
    float stretchingStiffness = attr.empty() ? 1.0f : attr.WideToFloat();

    attr = node->GetAttribute(L"DampingCoefficient", g_emptyString);
    float dampingCoefficient = attr.empty() ? 0.5f : attr.WideToFloat();

    attr = node->GetAttribute(L"Friction", g_emptyString);
    float friction = attr.empty() ? 0.5f : attr.WideToFloat();

    attr = node->GetAttribute(L"Pressure", g_emptyString);
    float pressure = attr.empty() ? 1.0f : attr.WideToFloat();

    attr = node->GetAttribute(L"TearFactor", g_emptyString);
    float tearFactor = attr.empty() ? 1.5f : attr.WideToFloat();

    attr = node->GetAttribute(L"CollisionResponseCoefficient", g_emptyString);
    float collisionResponse = attr.empty() ? 0.2f : attr.WideToFloat();

    attr = node->GetAttribute(L"AttachmentResponseCoefficient", g_emptyString);
    float attachmentResponse = attr.empty() ? 0.2f : attr.WideToFloat();

    attr = node->GetAttribute(L"AttachmentTearFactor", g_emptyString);
    float attachmentTearFactor = attr.empty() ? 1.5f : attr.WideToFloat();

    attr = node->GetAttribute(L"SolverIterations", g_emptyString);
    unsigned int solverIterations = attr.empty() ? 5 : static_cast<unsigned int>(attr.WideToLong());

    attr = node->GetAttribute(L"WakeUpCounter", g_emptyString);
    float wakeUpCounter = attr.empty() ? NX_SLEEP_INTERVAL : attr.WideToFloat();

    attr = node->GetAttribute(L"SleepLinearVelocity", g_emptyString);
    WriteClothSettings(this, node, out, attr, thickness, density, bendingStiffness, stretchingStiffness,
                       dampingCoefficient, friction, pressure, tearFactor, collisionResponse, attachmentResponse,
                       attachmentTearFactor, solverIterations, wakeUpCounter,
                       attr.empty() ? -1.0f : attr.WideToFloat());

    WriteClothFlag(node, out, 0x1843, L"CF_PRESSURE");
    WriteClothFlag(node, out, 0x1844, L"CF_STATIC");
    WriteClothFlag(node, out, 0x1845, L"CF_DISABLE_COLLISION");
    WriteClothFlag(node, out, 0x1846, L"CF_SELFCOLLISION");
    WriteClothFlag(node, out, 0x1847, L"CF_VISUALIZATION");
    WriteClothFlag(node, out, 0x1848, L"CF_GRAVITY");
    WriteClothFlag(node, out, 0x1849, L"CF_BENDING");
    WriteClothFlag(node, out, 0x184a, L"CF_BENDING_ORTHO");
    WriteClothFlag(node, out, 0x184b, L"CF_DAMPING");
    WriteClothFlag(node, out, 0x184c, L"CF_COLLISION_TWOWAY");
    WriteClothFlag(node, out, 0x184d, L"CF_TRIANGLE_COLLISION");
    WriteClothFlag(node, out, 0x184e, L"CF_TEARABLE");
    WriteClothFlag(node, out, 0x184f, L"CF_HARDWARE");
    WriteClothFlag(node, out, 0x1850, L"CF_COMDAMPING");

    WriteClothFlag(node, out, 0x17af, L"TAG_COLLISIONMASK_ALL");
    WriteClothFlag(node, out, 0x17b0, L"TAG_COLLISIONMASK_NONE");
    WriteClothFlag(node, out, 0x17b1, L"TAG_COLLISIONMASK_ITEMS");
    WriteClothFlag(node, out, 0x17b2, L"TAG_COLLISIONMASK_CREATURES");
    WriteClothFlag(node, out, 0x17b3, L"TAG_COLLISIONMASK_PLACEABLES");
    WriteClothFlag(node, out, 0x17b4, L"TAG_COLLISIONMASK_TRIGGERS");
    WriteClothFlag(node, out, 0x17b5, L"TAG_COLLISIONMASK_STATICGEOMETRY");
    WriteClothFlag(node, out, 0x1822, L"TAG_COLLISIONMASK_EFFECTS");
    WriteClothFlag(node, out, 0x1823, L"TAG_COLLISIONMASK_WAYPOINTS");
    WriteClothFlag(node, out, 0x17b6, L"TAG_COLLISIONMASK_NONWALKABLE");
    WriteClothFlag(node, out, 0x18a1, L"TAG_COLLISIONMASK_WALKABLE");
    WriteClothFlag(node, out, 0x1885, L"TAG_COLLISIONMASK_WATER");
    WriteClothFlag(node, out, 0x1897, L"TAG_COLLISIONMASK_TERRAIN_WALL");

    if (!meshChunk)
        return;
    Physics::MemoryStream *stream = CookClothMesh(meshChunk, &clothPoints, &clothIndices);
    if (!stream)
    {
        clothPoints.clear();
        clothIndices.clear();
        return;
    }
    Physics::MemoryReadStream readStream = stream->MakeReadStream();
    unsigned int offset = out->file->AppendByteArray(readStream.length, readStream.data);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(0x1858), offset);
    delete stream;
    clothPoints.clear();
    clothIndices.clear();
}

namespace GraphicsStructures
{
// FUNCTION: 0x005A4070
void XMLToGff4Converter::WriteMeshChunk(XML_Document_Node *xmlNode, Gff4::FlatRef *out)
{
    MeshChunkXMLBuilder *builder = new MeshChunkXMLBuilder(new MeshChunk, NullRef(), 0, 0, 0, 0);
    if (!builder)
        return;
    for (StreamData **it = v0a8.Begin(); it != v0a8.End(); ++it)
    {
        StreamDataXMLBuilder *stream = new StreamDataXMLBuilder;
        stream->keepFormat = 1;
        if ((*it)->kind == 1)
        {
            stream->SetIsIndexData();
            stream->SetIndexType((*it)->indexType);
            stream->SetIndexCount((*it)->count);
            stream->SetPrimitiveType((*it)->primitiveType);
        }
        else if ((*it)->kind == 2)
        {
            stream->SetHasSemantic();
            stream->SetUsage((*it)->semantic);
            stream->SetDataType((*it)->elementType);
            stream->SetElementCount((*it)->count);
            if ((*it)->instance)
                stream->SetInstanced();
            if ((*it)->looping)
                stream->SetLooping();
            stream->SetFrequency((*it)->frequency);
        }
        stream->XMLNodeBuilder_data.buffer = (unsigned short *)(*it)->name50.c_str();
        stream->XMLNodeBuilder_data.length = (*it)->name50.size();
        stream->Finish();
        stream->XMLNodeBuilder_data.buffer = 0;
        stream->XMLNodeBuilder_data.length = 0;
        if (stream->isEmpty)
            delete stream;
        else
            builder->AddStream(stream);
    }
    builder->Finish();
    meshChunk = builder->TakeMeshChunk();
    if (!meshChunk->name.empty())
        out->SetStringField(2, &meshChunk->name);
    StoreDword(*out, 0x1f40, meshChunk->vertexSize);
    StoreDwordValue(*out, 0x1f41, meshChunk->vertexCount);
    StoreDwordValue(*out, 0x1f42, meshChunk->indexCount);
    StoreDwordValue(*out, 0x1f43, meshChunk->primitiveType);
    StoreDwordValue(*out, 0x1f44, meshChunk->indexFormat);

    Gff4::FlatFile *file = out->file;
    unsigned int vertices = file->AppendByteArray(meshChunk->GetVertexDataSize(), meshChunk->indexData);
    file = out->file;
    unsigned int indices = file->AppendByteArray(meshChunk->GetIndexDataSize(), meshChunk->vertexData);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(0x1f56), vertices);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(0x1f57), indices);

    Gff4::Field *field = out->GetTemplateView().FindFieldById(0x1f54);
    Gff4::FlatRef bounds;
    if (field)
    {
        unsigned int offset = field->offset;
        Gff4::TypeWord type = field->typeWord;
        bounds.Set(out->file, static_cast<unsigned short>(type), out->dataOffset + offset);
    }
    else
        bounds.Set(out->file, 0, 0);
    Math::Sphere sphere;
    Math::AABB box;
    meshChunk->GetBounds(&sphere, &box);
    StoreVector(bounds, 0x1f51, box.min, 1.0f);
    StoreVector(bounds, 0x1f52, box.max, 1.0f);
    StoreVector(bounds, 0x1f53, sphere.center, sphere.radius);

    VertexElement *elements = meshChunk->vertexElements;
    unsigned int count = CountVertexElements(elements);
    Gff4::FlatFile *vertexFile = out->file;
    unsigned int offset = vertexFile->AllocStructArray(tmplVertexDecl, count, 0);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(0x1f59), offset);
    Gff4::FlatListRef list;
    out->file->GetOffsetFirstRefAt(static_cast<void *>(&list), offset);
    for (unsigned int i = 0; i < count; ++i)
    {
        Gff4::TemplateView view;
        Gff4::FlatRef ref;
        list.GetElement(ref, i, view);
        WriteVertexDeclaratorElement(&elements[i], &ref);
    }
    v0a8.DeleteAll(false);
    delete builder;
}

} // namespace GraphicsStructures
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

static __forceinline Gff4::FlatRef EmptyExportRef()
{
    Gff4::FlatRef ref;
    ref.file = 0;
    return ref;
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
        vectors.normal1.v = Vector3f::UnitX().simd;
    else
        ParseVector3Text(text, &vectors.normal1.x);
    text = node->GetAttribute(L"LocalNormal2", g_emptyString);
    vectors.normal2.x = 0.0f;
    vectors.normal2.y = 0.0f;
    vectors.normal2.z = 0.0f;
    if (text.empty())
        vectors.normal2.v = Vector3f::UnitX().simd;
    else
        ParseVector3Text(text, &vectors.normal2.x);
    text = node->GetAttribute(L"LocalAnchor1", g_emptyString);
    vectors.anchor1.x = 0.0f;
    vectors.anchor1.y = 0.0f;
    vectors.anchor1.z = 0.0f;
    if (text.empty())
        vectors.anchor1.v = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &vectors.anchor1.x);
    text = node->GetAttribute(L"LocalAnchor2", g_emptyString);
    vectors.anchor2.x = 0.0f;
    vectors.anchor2.y = 0.0f;
    vectors.anchor2.z = 0.0f;
    if (text.empty())
        vectors.anchor2.v = Vector3f::Zero().simd;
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

// FUNCTION: 0x005A60D0
GraphicsStructures::XMLToGff4Converter::XMLToGff4Converter(const char *xml, int size)
    : root(0), f9c(false), f9d(false), unkA0(0), fA4(false), v0a8(0), meshChunk(0), shapeVolume(0.0f), nodeStack(0),
      boneIndexCount(0), l0d4(EmptyExportRef()), f108(0x20484d4d, 0x312e3056), f1b4(0x20594850, 0x312e3056)
{
    XMLParser3000::ExpatParser parser;
    XML_Document_Node *node = new XML_Document_Node;
    bool parsed = parser.Parse(xml, size, node);
    if (parsed)
    {
        root = new XML_Document_Node * (0);
        XML_Document_Node *child = node->children[0];
        *root = child;
    }
}

static __forceinline bool HasChildDescendant(const std::vector<XML_Document_Node *>::const_iterator &child,
                                             const ECBase::ECString &name)
{
    return (*child)->HasDescendant(&name);
}

// FUNCTION: 0x005A62B0
void GraphicsStructures::XMLToGff4Converter::ReadXMLModelNodes(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    PushNodeType(node->GetName());
    if (node->children.size() != 0)
    {
        Gff4::FlatFile *file = ref->file;
        unsigned long offset;
        std::vector<unsigned long> offsets;
        const std::vector<XML_Document_Node *> &children = node->children;
        for (std::vector<XML_Document_Node *>::const_iterator it = children.begin(); it != children.end(); ++it)
        {
            ECBase::ECString name = (*it)->GetName();
            if (name.EqualsNoCase(L"Data") && GetCurrentNodeType() == 16)
            {
                Gff4::FlatRef emptyChild;
                emptyChild.file = 0;
                ReadXMLModelNodes(*it, &emptyChild);
            }
            else
            {
                if (name.EqualsNoCase(L"Node") || name.EqualsNoCase(L"BoneHierarchy"))
                    offset = file->AllocStruct(tmplNode, 0);
                else if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
                    offset = file->AllocStruct(tmplMesh, 0);
                else if (name.EqualsNoCase(L"NodePointLight") || name.EqualsNoCase(L"NodeLightHierarchy"))
                    offset = file->AllocStruct(tmplPointLight, 0);
                else if (name.EqualsNoCase(L"NodeWeapontrail"))
                    offset = file->AllocStruct(tmplWeaponTrail, 0);
                else if (name.EqualsNoCase(L"NodeAmbientLight"))
                    offset = file->AllocStruct(tmplAmbientLight, 0);
                else if (name.EqualsNoCase(L"NodeLightProbe"))
                {
                    offset = file->AllocStruct(tmplLightProbe, 0);
                }
                else if (name.EqualsNoCase(L"NodeCrustHierarchy"))
                    offset = file->AllocStruct(tmplCrust, 0);
                else if (name.EqualsNoCase(L"NodeEmitter"))
                    offset = file->AllocStruct(tmplEmitter, 0);
                else if (name.EqualsNoCase(L"AgeMap"))
                    offset = file->AllocStruct(tmplAgeMap, 0);
                else if (name.EqualsNoCase(L"AgeMapElement"))
                    offset = file->AllocStruct(tmplAgeMapElement, 0);
                else if (name.EqualsNoCase(L"SplatParticle"))
                    offset = file->AllocStruct(tmplSplat, 0);
                else if (name.EqualsNoCase(L"SpawnVolume"))
                    offset = file->AllocStruct(tmplSpawnVolume, 0);
                else if (name.EqualsNoCase(L"EmitterAttachments"))
                    offset = file->AllocStruct(tmplEmitterAttachmentList, 0);
                else if (name.EqualsNoCase(L"EmitterAttachment"))
                    offset = file->AllocStruct(tmplEmitterAttachment, 0);
                else if (name.EqualsNoCase(L"NodeTerrain"))
                    offset = file->AllocStruct(tmplTerrain, 0);
                else if (name.EqualsNoCase(L"NodeGUI"))
                    offset = file->AllocStruct(unk29C, 0);
                else if (name.EqualsNoCase(L"NodeCloth"))
                    offset = file->AllocStruct(tmplCloth, 0);
                else if (name.EqualsNoCase(L"MeshGroup"))
                    offset = file->AllocStruct(tmplMeshGroup, 0);
                else if (name.EqualsNoCase(L"ClothAttachments"))
                    offset = file->AllocStruct(tmplClothAttachmentList, 0);
                else if (name.EqualsNoCase(L"ClothAttachment"))
                    offset = file->AllocStruct(tmplClothAttachment, 0);
                else if (name.EqualsNoCase(L"Translation"))
                    offset = file->AllocStruct(tmplTranslation, 0);
                else if (name.EqualsNoCase(L"Rotation"))
                    offset = file->AllocStruct(tmplRotation, 0);
                else if (name.EqualsNoCase(L"Scale"))
                    offset = file->AllocStruct(tmplScale, 0);
                else if (name.EqualsNoCase(L"Attribute"))
                    offset = file->AllocStruct(tmplAttribute, 0);
                else if (name.EqualsNoCase(L"Export"))
                    offset = file->AllocStruct(tmplExport, 0);
                else if (name.EqualsNoCase(L"BoundingBox"))
                    offset = file->AllocStruct(tmplBoundingBox, 0);
                else if (name.EqualsNoCase(L"Data"))
                    offset = file->AllocStruct(tmplData, 0);
                else if (name.EqualsNoCase(L"NodeUsePoint"))
                    offset = file->AllocStruct(tmplUserProp, 0);
                else if (name.EqualsNoCase(L"NodeSnaptoPoint"))
                    offset = file->AllocStruct(tmplSnap, 0);
                else if (name.EqualsNoCase(L"NodeEmitterTarget"))
                    offset = file->AllocStruct(tmplEmitterTarget, 0);
                else if (name.EqualsNoCase(L"ReflectionMap"))
                    offset = file->AllocStruct(tmplReflection, 0);
                else if (name.EqualsNoCase(L"IrradianceMap"))
                    offset = file->AllocStruct(tmplIrradiance, 0);
                else if (name.EqualsNoCase(L"NodeEmitterGroup"))
                    offset = file->AllocStruct(tmplEmitterGroup, 0);
                else
                {
                    name.EqualsNoCase(L"CollisionObject");
                    continue;
                }
                offsets.push_back(offset);
                Gff4::FlatRef allocatedChild;
                file->GetRefAtOffset(&allocatedChild, offset);
                ReadXMLModelNodes(*it, &allocatedChild);
            }
        }
        if (!offsets.empty())
        {
            unsigned blockOffset = file->AddCountedBlock(offsets.size(), 0);
            ref->SetOffsetField(ref->GetTemplateView().FindFieldById(6999), blockOffset);
            std::pair<Gff4::FlatFile *, unsigned> list = file->GetBlockRef(blockOffset);
            // The count is followed by (type word, byte offset) entries.
            for (unsigned i = 0; i < offsets.size(); ++i)
            {
                const unsigned long &childOffset = offsets[i];
                std::pair<Gff4::FlatFile *, unsigned> entry(list.first,
                                                            list.second + sizeof(unsigned) + i * 2 * sizeof(unsigned));
                Gff4::FlatRef child;
                WriteModelChildEntry(entry, *file->GetRefAtOffset(&child, childOffset));
            }
        }
    }
    ECBase::ECString name = node->GetName();
    if (name.EqualsNoCase(L"ModelHierarchy"))
    {
        ReadXMLModelHierarchy(node, ref, true);
    }
    else if (name.EqualsNoCase(L"NodePointLight") || name.EqualsNoCase(L"NodeLightHierarchy"))
    {
        ReadXMLNodeLight(node, ref, name.EqualsNoCase(L"NodeLightHierarchy"));
    }
    else if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
    {
        ReadXMLNodeMesh(node, ref, true);
    }
    else if (name.EqualsNoCase(L"Node") || name.EqualsNoCase(L"BoneHierarchy"))
    {
        ReadXMLNode(node, ref, true);
    }
    else if (name.EqualsNoCase(L"NodeWeapontrail"))
    {
        ReadXMLNodeWeapontrail(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeAmbientLight"))
    {
        ReadXMLNodeAmbientLight(node, ref);
    }
    // Keep calls to the folded readers at their distinct original dispatch sites.
    else if (name.EqualsNoCase(L"NodeLightProbe"))
    {
        ReadXMLNamedNode(node, ref);
        _ReadBarrier();
    }
    else if (name.EqualsNoCase(L"NodeEmitter"))
    {
        ReadXMLNodeEmitter(node, ref);
    }
    else if (name.EqualsNoCase(L"SplatParticle"))
    {
        ReadXMLSplatParticle(node, ref);
    }
    else if (name.EqualsNoCase(L"AgeMap"))
    {
        ReadXMLAgeMap(node, ref);
    }
    else if (name.EqualsNoCase(L"AgeMapElement"))
    {
        ReadXMLAgeMapElement(node, ref);
    }
    else if (name.EqualsNoCase(L"SpawnVolume"))
    {
        ReadXMLSpawnVolume(node, ref);
    }
    else if (name.EqualsNoCase(L"EmitterAttachments"))
    {
        // The recursive walk has already written the attachment list.
    }
    else if (name.EqualsNoCase(L"EmitterAttachment"))
    {
        ReadXMLEmitterAttachment(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeTerrain"))
    {
        ReadXMLNodeTerrain(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeGUI"))
    {
        ReadXMLNodeTerrain(node, ref);
        _WriteBarrier();
    }
    else if (name.EqualsNoCase(L"NodeCloth"))
    {
        ReadXMLNodeCloth(node, ref);
    }
    else if (name.EqualsNoCase(L"MeshGroup"))
    {
        WriteMeshChunk(node, ref);
    }
    else if (name.EqualsNoCase(L"ClothAttachments"))
    {
        // The recursive walk has already written the attachment list.
    }
    else if (name.EqualsNoCase(L"ClothAttachment"))
    {
        ReadXMLClothAttachment(node, ref);
    }
    else if (name.EqualsNoCase(L"VertexMasses"))
    {
        ReadXMLVertexMasses(node, ref);
    }
    else if (name.EqualsNoCase(L"VertexFlags"))
    {
        ReadXMLVertexFlags(node, ref);
    }
    else if (name.EqualsNoCase(L"Translation"))
    {
        ReadXMLTranslation(node, ref);
    }
    else if (name.EqualsNoCase(L"Rotation"))
    {
        ReadXMLRotation(node, ref);
    }
    else if (name.EqualsNoCase(L"Scale"))
    {
        ReadXMLScale(node, ref);
    }
    else if (name.EqualsNoCase(L"Attribute"))
    {
        ReadXMLAttribute(node, ref);
    }
    else if (name.EqualsNoCase(L"Export"))
    {
        ReadXMLExport(node, ref);
    }
    else if (name.EqualsNoCase(L"BoundingBox"))
    {
        ReadXMLBoundingBox(node, ref);
    }
    else if (name.EqualsNoCase(L"Data"))
    {
        ReadXMLData(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeCrustHierarchy"))
    {
        ReadXMLNodeCrustHierarchy(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeUsePoint"))
    {
        ReadXMLNamedNode(node, ref);
        _WriteBarrier();
    }
    else if (name.EqualsNoCase(L"NodeSnaptoPoint"))
    {
        ReadXMLNamedNode(node, ref);
        _ReadWriteBarrier();
    }
    else if (name.EqualsNoCase(L"NodeEmitterTarget"))
    {
        ReadXMLNamedNode(node, ref);
    }
    else if (name.EqualsNoCase(L"ReflectionMap"))
    {
        ReadXMLReflectionMap(node, ref);
    }
    else if (name.EqualsNoCase(L"IrradianceMap"))
    {
        ReadXMLIrradianceMap(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeEmitterGroup"))
    {
        ReadXMLNodeEmitterGroup(node, ref);
    }
    PopNodeType();
}

// FUNCTION: 0x005A7090
unsigned char GraphicsStructures::XMLToGff4Converter::ReadXMLPhysicsNodes(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    PushNodeType(node->GetName());
    if (node->children.size() != 0)
    {
        Gff4::FlatFile *file = ref->file;
        std::vector<unsigned long> offsets;
        const std::vector<XML_Document_Node *> &children = node->children;
        for (std::vector<XML_Document_Node *>::const_iterator it = children.begin(); it != children.end(); ++it)
        {
            ECBase::ECString name = (*it)->GetName();
            if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
            {
                if (!HasChildDescendant(it, L"CollisionObject"))
                    continue;
            }
            if (name.EqualsNoCase(L"VertexData") || name.EqualsNoCase(L"IndexData"))
            {
                Gff4::FlatRef emptyChild;
                emptyChild.file = 0;
                ReadXMLPhysicsNodes(*it, &emptyChild);
            }
            else
            {
                unsigned long offset;
                if (name.EqualsNoCase(L"Node") || name.EqualsNoCase(L"BoneHierarchy"))
                    offset = file->AllocStruct(tmplNode, 0);
                else if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
                    offset = file->AllocStruct(tmplMesh, 0);
                else if (name.EqualsNoCase(L"CollisionObject"))
                    offset = file->AllocStruct(tmplPhyCollisionObject, 0);
                else if (name.EqualsNoCase(L"Shape"))
                    offset = file->AllocStruct(tmplPhyShape, 0);
                else if (name.EqualsNoCase(L"Joint"))
                    offset = file->AllocStruct(tmplPhyJoint, 0);
                else
                {
                    if (name.EqualsNoCase(L"CollisionObject"))
                        continue;
                    if (name.EqualsNoCase(L"BoundingBox"))
                        continue;
                    if (name.EqualsNoCase(L"Translation"))
                        continue;
                    if (name.EqualsNoCase(L"Rotation"))
                        continue;
                    if (name.EqualsNoCase(L"Scale"))
                        continue;
                    if (name.EqualsNoCase(L"Attribute"))
                        continue;
                    if (name.EqualsNoCase(L"Export"))
                        continue;
                    if (name.EqualsNoCase(L"NodePointLight"))
                        continue;
                    if (name.EqualsNoCase(L"NodeCloth"))
                        continue;
                    if (name.EqualsNoCase(L"NodeCrustHierarchy"))
                        continue;
                    if (name.EqualsNoCase(L"NodeWeapontrail"))
                        continue;
                    if (name.EqualsNoCase(L"NodeEmitter"))
                        continue;
                    if (name.EqualsNoCase(L"NodeEmitterGroup"))
                        continue;
                    continue;
                }
                offsets.push_back(offset);
                Gff4::FlatRef child;
                file->GetRefAtOffset(&child, offset);
                ReadXMLPhysicsNodes(*it, &child);
            }
        }
        if (!offsets.empty())
        {
            unsigned block = file->AddCountedBlock(offsets.size(), 0);
            ref->SetOffsetField(ref->GetTemplateView().FindFieldById(6999), block);
            std::pair<Gff4::FlatFile *, unsigned> list = file->GetBlockRef(block);
            // The count is followed by (type word, byte offset) entries.
            for (unsigned i = 0; i < offsets.size(); ++i)
            {
                const unsigned long &childOffset = offsets[i];
                std::pair<Gff4::FlatFile *, unsigned> entry(list.first,
                                                            list.second + sizeof(unsigned) + i * 2 * sizeof(unsigned));
                Gff4::FlatRef child;
                WriteModelChildEntry(entry, *file->GetRefAtOffset(&child, childOffset));
            }
        }
    }
    ECBase::ECString name = node->GetName();
    if (name.EqualsNoCase(L"ModelHierarchy"))
        ReadXMLModelHierarchy(node, ref, false);
    else if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
        ReadXMLNodeMesh(node, ref, false);
    else if (name.EqualsNoCase(L"Node") || name.EqualsNoCase(L"BoneHierarchy"))
        ReadXMLNode(node, ref, false);
    else if (name.EqualsNoCase(L"CollisionObject"))
        ReadXMLCollisionObject(node, ref);
    else if (name.EqualsNoCase(L"Shape"))
        ReadXMLShape(node, ref);
    else if (name.EqualsNoCase(L"Joint"))
        ReadXMLJoint(node, ref);
    else if (name.EqualsNoCase(L"VertexData"))
        ReadXMLVertexData(node, ref);
    else if (name.EqualsNoCase(L"IndexData"))
        ReadXMLIndexData(node, ref);
    PopNodeType();
    return 1;
}

// FUNCTION: 0x005A78E0
void GraphicsStructures::XMLToGff4Converter::ReadXMLModelNodes(void *xmlNode, Gff4::FlatRef *ref)
{
    ReadXMLModelNodes(*static_cast<XML_Document_Node **>(xmlNode), ref);
}

// FUNCTION: 0x005A78F0
unsigned char GraphicsStructures::XMLToGff4Converter::ReadXMLPhysicsNodes(void *xmlNode, Gff4::FlatRef *ref)
{
    XML_Document_Node *node;
    memcpy(&node, xmlNode, sizeof(node));
    return ReadXMLPhysicsNodes(node, ref);
}

// FUNCTION: 0x005A7900
void GraphicsStructures::XMLToGff4Converter::DefineMMHTemplates(void *xmlNode, Gff4::FlatFile *flatFile)
{
    {
        Gff4::Template t(0x61746164); // 'data'
        t.AddField(0x1817, 4);
        t.AddField(0x1818, 0);
        t.AddField(0x1819, 4);
        t.AddField(0x181b, 0);
        t.AddField(0x181c, 0);
        t.AddField(0x181d, 4);
        t.AddField(0x181e, 4);
        t.AddField(0x181f, 4);
        AddTemplateField(t, 0x10, 0x8000000a);
        AddTemplateField(t, 8, 0x80000002);
        tmplData = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c727477); // 'wtrl'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1894, 8);
        t.AddField(0x1895, 8);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplWeaponTrail = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x786f6262); // 'bbox'
        t.AddField(0x17a6, 0xc);
        t.AddField(0x17a7, 0xc);
        tmplBoundingBox = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73646e62); // 'bnds'
        AddTemplateField(t, 0x1f51, 0xc);
        AddTemplateField(t, 0x1f52, 0xc);
        AddTemplateField(t, 0x1f53, 0xc);
        tmplBounds = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74727078); // 'xprt'
        t.AddField(0x185e, 4);
        t.AddField(0x17a4, 0xe);
        t.AddField(0x17a5, 4);
        t.AddField(0x1882, 4);
        tmplExport = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x72747461); // 'attr'
        t.AddField(0x17a1, 0xe);
        t.AddField(0x17a2, 0xe);
        tmplAttribute = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x61746f72); // 'rota'
        t.AddField(0x17a0, 0xd);
        tmplRotation = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c737274); // 'trsl'
        t.AddField(0x179f, 0xc);
        tmplTranslation = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c616373); // 'scal'
        t.AddField(0x1886, 8);
        tmplScale = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x20747461); // 'att '
        t.AddField(0x1851, 4);
        t.AddField(0x1853, 0);
        t.AddField(0x1854, 0);
        t.AddField(0x1855, 0xe);
        t.AddField(0x1856, 4);
        t.AddField(0x1857, 10);
        tmplClothAttachment = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c746163); // 'catl'
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplClothAttachmentList = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c647476); // 'vtdl'
        t.AddField(0x1f5a, 5);
        t.AddField(0x1f5b, 5);
        t.AddField(0x1f5c, 4);
        t.AddField(0x1f5d, 4);
        t.AddField(0x1f5e, 4);
        t.AddField(0x1f5f, 4);
        tmplVertexDecl = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7267736d); // 'msgr'
        t.AddField(6000, 0xe);
        t.AddField(8000, 4);
        t.AddField(0x1f41, 4);
        t.AddField(0x1f42, 4);
        t.AddField(0x1f43, 4);
        t.AddField(0x1f44, 4);
        AddTemplateField(t, 0x1f56, 0x80000000);
        AddTemplateField(t, 0x1f57, 0x80000000);
        AddTemplateField(t, 0x1f54, (unsigned int)tmplBounds | 0x40000000);
        AddTemplateField(t, 0x1f59, (unsigned int)tmplVertexDecl | 0xc0000000);
        tmplMeshGroup = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c636e); // 'nclt'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x1820, 0);
        t.AddField(0x1833, 8);
        t.AddField(0x1834, 8);
        t.AddField(0x1835, 8);
        t.AddField(0x1836, 8);
        t.AddField(0x1837, 8);
        t.AddField(0x1838, 8);
        t.AddField(0x1839, 8);
        t.AddField(0x183a, 8);
        t.AddField(0x183b, 8);
        t.AddField(0x183c, 8);
        t.AddField(0x183d, 8);
        t.AddField(0x183e, 4);
        t.AddField(0x183f, 10);
        t.AddField(0x1840, 8);
        t.AddField(0x1841, 8);
        t.AddField(0x1843, 0);
        t.AddField(0x1844, 0);
        t.AddField(0x1845, 0);
        t.AddField(0x1846, 0);
        t.AddField(0x1847, 0);
        t.AddField(0x1848, 0);
        t.AddField(0x1849, 0);
        t.AddField(0x184a, 0);
        t.AddField(0x184b, 0);
        t.AddField(0x184c, 0);
        t.AddField(0x184d, 0);
        t.AddField(0x184e, 0);
        t.AddField(0x184f, 0);
        t.AddField(0x1850, 0);
        t.AddField(0x17af, 0);
        t.AddField(0x17b0, 0);
        t.AddField(0x17b1, 0);
        t.AddField(0x17b2, 0);
        t.AddField(0x17b3, 0);
        t.AddField(0x17b4, 0);
        t.AddField(0x17b5, 0);
        t.AddField(0x1822, 0);
        t.AddField(0x1823, 0);
        t.AddField(0x17b6, 0);
        t.AddField(0x18a1, 0);
        t.AddField(0x1885, 0);
        t.AddField(0x1897, 0);
        AddTemplateField(t, 0x1858, 0x80000000);
        AddTemplateField(t, 0x1859, (unsigned int)tmplMeshGroup | 0x40000000);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplCloth = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74737263); // 'crst'
        t.AddField(6000, 0xe);
        t.AddField(0x185b, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplCrust = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6e72746e); // 'ntrn'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplTerrain = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74616d65); // 'emat'
        t.AddField(0x1866, 4);
        t.AddField(0x1867, 0xe);
        t.AddField(0x18c6, 0);
        t.AddField(0x18c7, 0);
        tmplEmitterAttachment = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73616d65); // 'emas'
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplEmitterAttachmentList = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x766e7073); // 'spnv'
        t.AddField(0x179d, 0);
        t.AddField(0x179e, 0);
        t.AddField(0x1893, 0);
        t.AddField(0x188d, 0);
        t.AddField(0x188e, 8);
        t.AddField(0x188f, 8);
        t.AddField(0x1890, 10);
        t.AddField(0x1891, 10);
        t.AddField(0x1892, 10);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplSpawnVolume = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c656d61); // 'amel'
        t.AddField(0x1798, 8);
        t.AddField(0x1799, 8);
        t.AddField(0x179a, 8);
        t.AddField(0x179b, 0xf);
        tmplAgeMapElement = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616d61); // 'amap'
        t.AddField(0x1797, 4);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplAgeMap = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746d656e); // 'nemt'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x177b, 8);
        t.AddField(0x177c, 8);
        t.AddField(0x177d, 8);
        t.AddField(0x177e, 8);
        t.AddField(0x177f, 8);
        t.AddField(0x1780, 8);
        t.AddField(0x1781, 8);
        t.AddField(0x1782, 8);
        t.AddField(0x189b, 8);
        t.AddField(0x189c, 8);
        t.AddField(0x1783, 8);
        t.AddField(0x1784, 8);
        t.AddField(0x1785, 8);
        t.AddField(0x1786, 8);
        t.AddField(0x1787, 8);
        t.AddField(0x1788, 8);
        t.AddField(0x1789, 8);
        t.AddField(0x178a, 8);
        t.AddField(0x1828, 0xe);
        t.AddField(0x1829, 8);
        t.AddField(0x182a, 8);
        t.AddField(0x1795, 4);
        t.AddField(0x1796, 4);
        t.AddField(0x185a, 0);
        t.AddField(0x178c, 0);
        t.AddField(0x178e, 0);
        t.AddField(0x178f, 8);
        t.AddField(0x1790, 0);
        t.AddField(0x1791, 0);
        t.AddField(0x1792, 0);
        t.AddField(0x1793, 0);
        t.AddField(0x1794, 0);
        t.AddField(0x182b, 0);
        t.AddField(0x182c, 0);
        t.AddField(0x185f, 0);
        t.AddField(0x1863, 0);
        t.AddField(0x1887, 0xf);
        t.AddField(0x1888, 8);
        t.AddField(0x1889, 8);
        t.AddField(0x188c, 0xe);
        t.AddField(0x188a, 8);
        t.AddField(0x188b, 8);
        t.AddField(0x1896, 10);
        t.AddField(0x1899, 0);
        t.AddField(0x189a, 0);
        t.AddField(0x18a4, 4);
        t.AddField(0x18b1, 0);
        t.AddField(0x189e, 10);
        t.AddField(0x189f, 10);
        t.AddField(0x1824, 8);
        t.AddField(0x182d, 0);
        t.AddField(0x1825, 0);
        t.AddField(0x1826, 0);
        t.AddField(0x1827, 0);
        t.AddField(0x18a5, 0);
        t.AddField(0x18b5, 0xe);
        t.AddField(0x18b3, 0);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplEmitter = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x616c7073); // 'spla'
        t.AddField(0x18a6, 8);
        t.AddField(0x18a7, 8);
        t.AddField(0x18a8, 4);
        t.AddField(0x18a9, 4);
        t.AddField(0x18aa, 8);
        t.AddField(0x18ab, 8);
        t.AddField(0x18ac, 0);
        t.AddField(0x18ad, 8);
        t.AddField(0x18ae, 0);
        t.AddField(0x18af, 0);
        t.AddField(0x18b0, 0);
        t.AddField(0x18b4, 0xe);
        t.AddField(0x18c5, 0);
        t.AddField(0x18c8, 0xf);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplSplat = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x676d656e); // 'nemg'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplEmitterGroup = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x72706c6e); // 'nlpr'
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplLightProbe = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c66726e); // 'nrfl'
        t.AddField(0xc20, 0xe);
        tmplReflection = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7272696e); // 'nirr'
        t.AddField(0x186d, 0xe);
        t.AddField(0x18c0, 0x10);
        t.AddField(0x18c1, 0x10);
        t.AddField(0x18c2, 0x10);
        tmplIrradiance = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c616e); // 'nalt'
        t.AddField(6000, 0xe);
        t.AddField(0x177a, 0xf);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplAmbientLight = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c706e); // 'nplt'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 5);
        t.AddField(0x1777, 0xf);
        t.AddField(0x1778, 8);
        t.AddField(0x1869, 8);
        t.AddField(0x186a, 8);
        t.AddField(0x186b, 8);
        t.AddField(0x1779, 0);
        t.AddField(0x1898, 0);
        t.AddField(0x18c3, 0);
        t.AddField(0x18c9, 0);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplPointLight = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70727375); // 'usrp'
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplUserProp = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616e73); // 'snap'
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplSnap = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x67746d65); // 'emtg'
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplEmitterTarget = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x65646f6e); // 'node'
        t.AddField(6000, 0xe);
        t.AddField(0x18ba, 0);
        t.AddField(0x186e, 5);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplNode = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6868736d); // 'mshh'
        t.AddField(6000, 0xe);
        t.AddField(0x18a3, 0xe);
        t.AddField(0x1776, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x1820, 0);
        t.AddField(0x1821, 0);
        t.AddField(0x18a0, 0);
        t.AddField(0x189d, 0);
        t.AddField(0x1831, 0);
        t.AddField(0x1832, 0);
        t.AddField(0x18be, 0);
        t.AddField(0x18bf, 0xf);
        AddTemplateField(t, 0x186f, 0x80000004);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        t.AddField(0x18ca, 0);
        tmplMesh = flatFile->AddAlignedTemplate(&t);
    }

    Gff4::Template root(0x686c646d); // 'mdlh'
    root.AddField(6000, 0xe);
    root.AddField(0x1775, 0xe);
    root.AddField(0x1868, 0xe);
    root.AddField(0x1870, 4);
    root.AddField(0x1883, 4);
    AddTemplateField(root, 0x18a2, 0x8000000e);

    if (GetAttr(*(XML_Document_Node **)xmlNode, L"UseRemoteMaterial", L"0").WideToLong() != 0)
    {
        root.AddField(0x18bc, 0xc);
        root.AddField(0x18b7, 0xe);
        root.AddField(0x18b8, 8);
        root.AddField(0x18b9, 0);
        root.AddField(0x18bb, 8);
    }
    if (GetAttr(*(XML_Document_Node **)xmlNode, L"PreSimulateTime", g_emptyString).size() != 0)
    {
        root.AddField(0x18bd, 8);
    }
    AddTemplateField(root, 6999, 0xa000ffff);
    flatFile->SetRootTemplate(&root);
}

// FUNCTION: 0x005AA420
void GraphicsStructures::XMLToGff4Converter::DefinePHYTemplates(Gff4::FlatFile *flatFile)
{
    {
        Gff4::Template t(0x6a687073);
        t.AddField(0x17ca, 10);
        t.AddField(0x17cb, 8);
        t.AddField(0x17cc, 10);
        t.AddField(0x17cd, 10);
        t.AddField(0x17ce, 10);
        t.AddField(0x17cf, 10);
        t.AddField(0x17d0, 10);
        t.AddField(0x17d1, 10);
        t.AddField(0x17d2, 4);
        t.AddField(0x17d3, 4);
        tmplPhySpherical = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a766572);
        t.AddField(0x17d4, 10);
        t.AddField(0x17d5, 10);
        t.AddField(0x17d6, 8);
        t.AddField(0x17d7, 8);
        t.AddField(0x17d8, 4);
        t.AddField(0x17d9, 10);
        t.AddField(0x17da, 8);
        t.AddField(0x17db, 8);
        t.AddField(0x17dc, 0);
        t.AddField(0x17dd, 4);
        tmplPhyRevolute = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a796c70);
        t.AddField(0x17e2, 10);
        t.AddField(0x17e3, 10);
        t.AddField(0x17e4, 8);
        t.AddField(0x17e5, 8);
        t.AddField(0x17e6, 8);
        t.AddField(0x17e7, 8);
        t.AddField(0x17e8, 8);
        t.AddField(0x17e9, 0);
        t.AddField(0x17ea, 4);
        tmplPhyPulley = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a737270);
        tmplPhyPrismaticSpring = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a706970);
        tmplPhyPrismatic = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a647866);
        tmplPhyFixed = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a747364);
        t.AddField(0x17de, 8);
        t.AddField(0x17df, 8);
        t.AddField(0x17e0, 10);
        t.AddField(0x17e1, 4);
        tmplPhyDistance = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x206a3664);
        t.AddField(0x17eb, 4);
        t.AddField(0x17ec, 4);
        t.AddField(0x17ed, 4);
        t.AddField(0x17ee, 4);
        t.AddField(0x17ef, 4);
        t.AddField(0x17f0, 4);
        t.AddField(0x17f1, 0xc);
        t.AddField(0x17f2, 0xc);
        t.AddField(0x17f3, 0xc);
        t.AddField(0x17f4, 0xc);
        t.AddField(0x17f5, 0xc);
        t.AddField(0x17f6, 0xd);
        t.AddField(0x17f7, 4);
        t.AddField(0x17f8, 8);
        t.AddField(0x17f9, 8);
        t.AddField(0x17fa, 8);
        t.AddField(0x17fc, 4);
        t.AddField(0x17f8, 8);
        t.AddField(0x17fd, 8);
        t.AddField(0x17fe, 8);
        t.AddField(0x17ff, 4);
        t.AddField(0x1800, 8);
        t.AddField(0x1801, 8);
        t.AddField(0x1802, 8);
        t.AddField(0x1803, 4);
        t.AddField(0x1804, 8);
        t.AddField(0x1805, 8);
        t.AddField(0x1806, 8);
        t.AddField(0x1807, 4);
        t.AddField(0x1808, 8);
        t.AddField(0x1809, 8);
        t.AddField(0x180a, 8);
        t.AddField(0x180b, 4);
        t.AddField(0x180c, 8);
        t.AddField(0x180d, 8);
        t.AddField(0x180e, 8);
        t.AddField(0x180f, 10);
        t.AddField(0x1810, 10);
        t.AddField(0x1811, 10);
        t.AddField(0x1812, 8);
        t.AddField(0x1813, 8);
        t.AddField(0x1814, 8);
        t.AddField(0x1815, 4);
        t.AddField(0x1816, 4);
        tmplPhyJointD6 = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a6c7963);
        tmplPhyCylinder = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x20746e6a);
        t.AddField(0x17be, 0xe);
        t.AddField(0x17bf, 4);
        t.AddField(0x17c1, 10);
        t.AddField(0x17c2, 10);
        t.AddField(0x17c3, 10);
        t.AddField(0x17c4, 10);
        t.AddField(0x17c5, 10);
        t.AddField(0x17c6, 10);
        t.AddField(0x17c7, 8);
        t.AddField(0x17c8, 8);
        t.AddField(0x17c9, 0);
        AddTemplateField(t, 0x17c0, 0x2000ffff);
        tmplPhyJoint = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73787663);
        AddTemplateField(t, 0x17bd, 0x80000000);
        tmplPhyConvex = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7368736d);
        t.AddField(0x17ba, 4);
        t.AddField(0x17bb, 4);
        t.AddField(0x17bc, 8);
        AddTemplateField(t, 0x17bd, 0x80000000);
        tmplPhyMesh = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73687073);
        t.AddField(0x17b8, 8);
        tmplPhySphere = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73706163);
        t.AddField(0x17b8, 8);
        t.AddField(0x17b9, 8);
        tmplPhyCapsule = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73786f62);
        t.AddField(0x17b7, 10);
        tmplPhyBox = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616873);
        t.AddField(0x17aa, 4);
        t.AddField(0x1861, 0xe);
        t.AddField(0x17ab, 0xe);
        t.AddField(0x17ac, 0xd);
        t.AddField(0x17ad, 0xc);
        t.AddField(0x1865, 4);
        t.AddField(0x1860, 8);
        t.AddField(0x17af, 0);
        t.AddField(0x17b0, 0);
        t.AddField(0x17b1, 0);
        t.AddField(0x17b2, 0);
        t.AddField(0x17b3, 0);
        t.AddField(0x17b4, 0);
        t.AddField(0x17b5, 0);
        t.AddField(0x1822, 0);
        t.AddField(0x1823, 0);
        t.AddField(0x17b6, 0);
        t.AddField(0x18a1, 0);
        t.AddField(0x1885, 0);
        t.AddField(0x1897, 0);
        t.AddField(0x1864, 0);
        t.AddField(0x186c, 0);
        AddTemplateField(t, 0x1b56, 0x2000ffff);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplPhyShape = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a626f63);
        t.AddField(0x17a8, 8);
        t.AddField(0x17a9, 4);
        t.AddField(0x1865, 4);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplPhyCollisionObject = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x65646f6e);
        t.AddField(6000, 0xe);
        t.AddField(0x18ba, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplNode = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6868736d);
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplMesh = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x686c646d);
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        flatFile->SetRootTemplate(&t);
    }
}

// FUNCTION: 0x005AB820
bool GraphicsStructures::XMLToGff4Converter::BuildMMH(unsigned char **outData, int *outSize, unsigned int platform)
{
    if (root == 0)
    {
        return false;
    }
    DefineMMHTemplates(root, &f108);
    Gff4::FlatRef ref;
    f108.GetRootRef(&ref);
    ReadXMLModelNodes(root, &ref);
    f108.BuildImage(platform, outData, outSize);
    return true;
}

// FUNCTION: 0x005AB880
bool GraphicsStructures::XMLToGff4Converter::BuildPHY(unsigned char **outData, int *outSize, unsigned char *hasPhysics,
                                                      unsigned int platform)
{
    *hasPhysics = 0;
    if (root == 0)
    {
        return false;
    }
    DefinePHYTemplates(&f1b4);
    Gff4::FlatRef ref;
    f1b4.GetRootRef(&ref);
    unsigned char r = ReadXMLPhysicsNodes(root, &ref);
    *hasPhysics = r;
    f1b4.BuildImage(platform, outData, outSize);
    return true;
}
