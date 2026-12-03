#include "dao_vc8_intrin.h"
#include <intrin.h>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <NxConvexShapeDesc.h>
#include <NxTriangleMeshShapeDesc.h>
#include "Physics/ConvexShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/StreamData.h"
#include "GraphicsStructures/Array.h"
#include "XML_Document_Node.h"
#include "XMLParser3000/ExpatParser.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "WideStringStream.h"
#include <intrin.h>
#include "Gff4/FlatRef.h"
#include "Physics/MemoryStream.h"
#include "Physics/ClothMeshPrototype.h"
#include "Physics/PhysicsManager.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/VertexElement.h"
#include <new>
#include <stdlib.h>
#include "Gff4/FlatFile.h"
#include <string.h>
#pragma intrinsic(_ReadWriteBarrier)

extern ECBase::ECString g_emptyString;
extern float g_jointLimitInfinity;

// These vector members are called out of line in the executable.
template __declspec(noinline) unsigned int &std::vector<unsigned int>::back();

static __forceinline void AddTemplateField(Gff4::Template &t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}

static __forceinline ECBase::ECString &GetAttr(XML_Document_Node *n, const ECBase::ECString &name,
                                               const ECBase::ECString &def)
{
    return n->GetAttribute(name, const_cast<ECBase::ECString &>(def));
}

// FUNCTION: 0x0057A550
GraphicsStructures::XMLToGff4Converter::~XMLToGff4Converter()
{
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






// Keep the StreamData vector's push_back out of line as in the executable.
#pragma inline_depth(1)

#pragma inline_depth()

static __forceinline void SetFloatVal(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetDwordVal(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteVal(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
}






// ---- from g5.cpp

static __forceinline void SetFloatFieldByValue_599300(Gff4::FlatRef *ref, unsigned int id, float value)
{
    ref->SetFloatField(ref->GetTemplateView().FindFieldById(id), &value);
}

namespace Math
{
float __cdecl SphereVolume(float radius);
float __cdecl BoxVolume(float *extents);
float __cdecl CapsuleVolume(float length, float radius);
} // namespace Math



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


struct NameLiteral_5982A0 : ECBase::ECString
{
    NameLiteral_5982A0(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

struct SpawnVolumeVectors_5982A0
{
    __declspec(align(16)) float axis[4];
    __declspec(align(16)) float maxc[4];
    __declspec(align(16)) float minc[4];
};












static __forceinline void SetDwordById_5A4770(Gff4::FlatRef *ref, unsigned int id, unsigned int value)
{
    ref->SetDwordField(ref->GetTemplateView().FindFieldById(id), &value);
}

namespace GraphicsStructures
{
// 0x00599C40: the vector's first element, or null when it is empty; out of line
// with the vector in ecx.
template <class T> T *__fastcall VectorFrontOrNull(ECBase::ECDynArray<T> *v);
} // namespace GraphicsStructures

template __declspec(noinline) std::vector<long>::vector(unsigned int);
template __declspec(noinline) void std::vector<long>::_Tidy() throw();

// The original unit sees this body (noinline, still called out of line); it
// changes how the callers' stack slots are shared.
__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value)
{
    if (field)
        *(unsigned char *)GetFieldPtr(field) = *value;
}

static __forceinline void SetVector_g7(Gff4::FlatRef *out, unsigned int id, const Math::Vector4f &v)
{
    out->SetVector4Field(out->GetTemplateView().FindFieldById(id), &v.x);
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







#pragma intrinsic(_ReadWriteBarrier)

static __forceinline void SetFloatVal_g8(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetDwordVal_g8(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteVal_g8(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteById_g8(Gff4::FlatRef *out, unsigned int id, unsigned char value)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), &value);
}

static __forceinline void SetDwordById_g8(Gff4::FlatRef *out, unsigned int id, unsigned int value)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), &value);
}

struct TemplateViewTemp_g8
{
    Gff4::TemplateView view;
    __forceinline TemplateViewTemp_g8()
    {
    }
};

static __forceinline void SetDwordByIdT_g8(Gff4::FlatRef *out, unsigned int id, unsigned int value,
                                           const TemplateViewTemp_g8 &temp = TemplateViewTemp_g8())
{
    out->SetDwordField(out->GetTemplateView((void *)&temp)->FindFieldById(id), &value);
}

static __forceinline void SetFloatByIdT_g8(Gff4::FlatRef *out, unsigned int id, float value,
                                           const TemplateViewTemp_g8 &temp = TemplateViewTemp_g8())
{
    out->SetFloatField(out->GetTemplateView((void *)&temp)->FindFieldById(id), &value);
}

static __forceinline void SetByteByIdT_g8(Gff4::FlatRef *out, unsigned int id, unsigned char value,
                                          const TemplateViewTemp_g8 &temp = TemplateViewTemp_g8())
{
    out->SetByteField(out->GetTemplateView((void *)&temp)->FindFieldById(id), &value);
}

static __forceinline void SetByteRefT_g8(Gff4::FlatRef *out, unsigned int id, const unsigned char &value,
                                         const TemplateViewTemp_g8 &temp = TemplateViewTemp_g8())
{
    out->SetByteField(out->GetTemplateView((void *)&temp)->FindFieldById(id), &value);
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
};




// ---- from wrap.cpp



// ---- mesh-shape and stream readers





static __forceinline Gff4::FlatRef EmptyExportRef()
{
    Gff4::FlatRef ref;
    ref.file = 0;
    return ref;
}


// The spawn-volume stream calls these ECDynArray accessors out of line.
template __declspec(noinline) float *ECBase::ECDynArray<float>::Begin();
template __declspec(noinline) float *ECBase::ECDynArray<float>::End();
template <> GraphicsStructures::Array<Math::Vector4f>::~Array() throw();

static __forceinline Gff4::Field *FindSpawnField(Gff4::FlatRef *ref, unsigned int id)
{
    Gff4::TemplateView view;
    return ref->GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline unsigned int AppendSpawnVectors(Gff4::FlatFile *file,
                                                     GraphicsStructures::Array<Math::Vector4f> &vectors)
{
    return file->AppendVector4Array(vectors.size, &vectors[0]);
}


namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0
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

