// The original translation unit of the object 0x00596940..0x005AB8F0 (XMLToGff4Converter).

#include "PCH/PhysicsPCH.h"
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatListRef.h"
#include "Gff4/FlatRef.h"
#include "Gff4/GenericListEntry.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "GraphicsStructures/StreamData.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/ZeroVector4.h"
#include "Math/Color4f.h"
#include "Math/Math.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Physics/ClothMeshPrototype.h"
#include "Physics/ConvexShapePrototype.h"
#include "Physics/MemoryStream.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/PhysicsManager.h"
#include "WStringMap.h"
#include "WideStringStream.h"
#include "XMLParser3000/ExpatParser.h"
#include "XML_Document_Node.h"
#include <algorithm>
#include <istream>
#include <limits>
#include <list>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <utility>
#include <vector>
#include <wchar.h>
#include <xmmintrin.h>

// External COMDAT owned by GUIPaperdollScene.cpp.
typedef std::list<std::pair<const unsigned int, unsigned int> > FlatFileRefList;
template <> void FlatFileRefList::_Insert(FlatFileRefList::iterator, const FlatFileRefList::value_type &);

#pragma intrinsic(_ReadBarrier, _WriteBarrier, _ReadWriteBarrier)

extern ECBase::ECString g_emptyString;

float g_jointLimitInfinity = std::numeric_limits<float>::infinity();

static inline Gff4::Field *FindTemplateField(const Gff4::FlatRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    return out->GetTemplateView(&view)->FindFieldById(id);
}

static inline void SetOffsetById(Gff4::FlatRef *out, unsigned int id, unsigned int v)
{
    out->SetOffsetField(FindTemplateField(out, id), v);
}

static inline void SetDwordFieldById(const Gff4::FlatRef *out, unsigned int id, const unsigned int &v)
{
    out->SetDwordField(FindTemplateField(out, id), &v);
}

static inline void SetFloatFieldById(Gff4::FlatRef *out, unsigned int id, const float &v)
{
    out->SetFloatField(FindTemplateField(out, id), &v);
}

static inline void SetByteFieldById(Gff4::FlatRef *out, unsigned int id, const unsigned char &v)
{
    out->SetByteField(FindTemplateField(out, id), &v);
}

static inline void SetNumericByteFieldById(Gff4::FlatRef *out, unsigned int id, unsigned int value)
{
    SetByteFieldById(out, id, static_cast<unsigned char>(value));
}

static inline void SetVectorFieldById(Gff4::FlatRef *out, unsigned int id, const Math::Vector4f &v)
{
    out->SetVector4Field(FindTemplateField(out, id), v);
}

static inline const ECBase::ECString &GetAttr(XML_Document_Node *n, const ECBase::ECString &name,
                                              const ECBase::ECString &def)
{
    return n->GetAttribute(name, def);
}

// Points a prototype at the parsed vertex (xyz floats) and triangle (3 indices) lists for cooking.
static __forceinline void SetCookSource(Physics::ConvexShapePrototype &shape, std::vector<float> &vertices,
                                        std::vector<unsigned> &indices)
{
    shape.triangles = &indices[0];
    shape.points = &vertices[0];
    shape.numVertices = vertices.size() / 3;
    shape.numTriangles = indices.size() / 3;
    shape.pointStrideBytes = 3 * sizeof(float);
    shape.triangleIndexStride = sizeof(unsigned);
}

static __forceinline void SetCookSource(Physics::MeshShapePrototype &shape, std::vector<float> &vertices,
                                        std::vector<unsigned> &indices)
{
    shape.triangleIndices = &indices[0];
    shape.vertices = &vertices[0];
    shape.vertexCount = vertices.size() / 3;
    shape.triangleCount = indices.size() / 3;
    shape.vertexStrideBytes = 3 * sizeof(float);
    shape.indexSizeBytes = sizeof(unsigned);
}

// The XML drive tuple stores the drive type followed by spring, damping, and force limit.
typedef std::pair<unsigned int, Vector3> JointDrive;

static inline JointDrive DefaultJointDrive()
{
    return JointDrive(0, Vector3(0.0f, 0.0f, g_jointLimitInfinity));
}

typedef Math::Vector4f Vec4;

static __forceinline void WriteJointDrive(Gff4::FlatRef *ref, unsigned int firstField, const JointDrive &drive)
{
    SetDwordFieldById(ref, firstField, drive.first);
    SetFloatFieldById(ref, firstField + 1, drive.second.x);
    SetFloatFieldById(ref, firstField + 2, drive.second.y);
    SetFloatFieldById(ref, firstField + 3, drive.second.z);
}

static inline void WriteJointLimit(Gff4::FlatRef *ref, unsigned int id, const Vec4 &limit)
{
    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(id), limit);
}

namespace GraphicsStructures
{
static inline Gff4::FlatRef NullRef()
{
    Gff4::FlatRef ref;
    ref.file = 0;
    return ref;
}

static inline void StoreVector(Gff4::FlatRef &ref, unsigned int id, const Math::Vector4f &v, float w)
{
    Math::Vector4f value(v.x, v.y, v.z, w);
    ref.SetVector4Field(ref.GetTemplateView().FindFieldById(id), value);
}

} // namespace GraphicsStructures

static __forceinline void WriteModelChildEntry(const Gff4::FlatBlockRef &entry, Gff4::FlatRef child)
{
    unsigned offset = child.GetDataPtr() - entry.file->data.Begin();
    memcpy(entry.file->data.Begin() + entry.offset + sizeof(unsigned), &offset, sizeof(offset));
    // The first word identifies a struct reference and its template.
    unsigned tag = child.index | 0x40000000;
    memcpy(entry.file->data.Begin() + entry.offset, &tag, sizeof(tag));
}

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

// FUNCTION: 0x00596980
int GraphicsStructures::XMLToGff4Converter::ParseExportControllerType(ECBase::ECString *name)
{
    if (name->EqualsNoCase(L"Vector3"))
        return 0;
    if (name->EqualsNoCase(L"Vector4"))
        return 1;
    if (name->EqualsNoCase(L"Quaternion"))
        return 2;
    if (name->EqualsNoCase(L"Float32"))
        return 3;
    if (name->EqualsNoCase(L"Float64"))
        return 4;
    if (name->EqualsNoCase(L"Int32"))
        return 5;
    if (name->EqualsNoCase(L"Gob_Vector3"))
        return 6;
    if (name->EqualsNoCase(L"Gob_Vector4"))
        return 7;
    if (name->EqualsNoCase(L"Gob_Quaternion"))
        return 8;
    if (name->EqualsNoCase(L"Color4"))
        return 9;
    return name->EqualsNoCase(L"UInt32") ? 0xa : -1;
}

// FUNCTION: 0x00596AA0
int GraphicsStructures::XMLToGff4Converter::ParseEmitterType(ECBase::ECString *name)
{
    return name->EqualsNoCase(L"Explosion") != 0;
}

// FUNCTION: 0x00596AC0
unsigned char GraphicsStructures::XMLToGff4Converter::ParseFlipbookType(ECBase::ECString *name)
{
    unsigned char r = 0;
    if (name->EqualsNoCase(L"ContactSheet"))
    {
        r = 1;
    }
    else if (name->EqualsNoCase(L"Volume"))
    {
        r = 2;
    }
    return r;
}

// FUNCTION: 0x00596B00
int GraphicsStructures::XMLToGff4Converter::ParseOrientationBehavior(ECBase::ECString *name)
{
    if (name->EqualsNoCase(L"None"))
        return 0;
    if (name->EqualsNoCase(L"BillboardToEmitterZ"))
        return 1;
    if (name->EqualsNoCase(L"BillboardToWorldZ"))
        return 2;
    if (name->EqualsNoCase(L"AlignedToParticleDirection"))
        return 3;
    return name->EqualsNoCase(L"AlignedToWorldZ") ? 4 : 0;
}

// FUNCTION: 0x00596B80
int GraphicsStructures::XMLToGff4Converter::ParseParticleInheritance(ECBase::ECString *name)
{
    if (name->EqualsNoCase(L"None"))
        return 0;
    if (name->EqualsNoCase(L"InheritFromEmitter"))
        return 1;
    if (name->EqualsNoCase(L"InheritFromParent"))
        return 2;
    if (name->EqualsNoCase(L"InheritFromObjectBase"))
        return 3;
    if (name->EqualsNoCase(L"InheritFromParentToolsetHack"))
        return 4;
    return name->EqualsNoCase(L"InheritFromObjectBaseToolsetHack") ? 5 : 0;
}

// FUNCTION: 0x00596C20
int GraphicsStructures::XMLToGff4Converter::ParseCollisionObjectType(const ECBase::ECString &staticValue,
                                                                     const ECBase::ECString &kinematicValue)
{
    if (staticValue.EqualsNoCase(L"true"))
        return 2;
    return kinematicValue.EqualsNoCase(L"true") ? 1 : 0;
}

// FUNCTION: 0x00596C60
int GraphicsStructures::XMLToGff4Converter::ParseShapeType(ECBase::ECString *typeName)
{
    if (typeName->EqualsNoCase(L"Box"))
        return 2;
    if (typeName->EqualsNoCase(L"Capsule"))
        return 3;
    if (typeName->EqualsNoCase(L"Sphere"))
        return 1;
    if (typeName->EqualsNoCase(L"Mesh"))
        return 5;
    return typeName->EqualsNoCase(L"Convex") ? 4 : -1;
}

// FUNCTION: 0x00596CF0
int GraphicsStructures::XMLToGff4Converter::ParseJointType(ECBase::ECString *typeName)
{
    if (typeName->EqualsNoCase(L"Cylindrical"))
    {
        return 0;
    }
    if (typeName->EqualsNoCase(L"6DOF"))
    {
        return 1;
    }
    if (typeName->EqualsNoCase(L"Distance"))
    {
        return 2;
    }
    if (typeName->EqualsNoCase(L"Fixed"))
    {
        return 3;
    }
    if (typeName->EqualsNoCase(L"PointInPlane"))
    {
        return 4;
    }
    if (typeName->EqualsNoCase(L"PointOnLine"))
    {
        return 5;
    }
    if (typeName->EqualsNoCase(L"Prismatic"))
    {
        return 6;
    }
    if (typeName->EqualsNoCase(L"Pulley"))
    {
        return 7;
    }
    if (typeName->EqualsNoCase(L"Revolute"))
    {
        return 8;
    }
    return typeName->EqualsNoCase(L"Spherical") ? 9 : -1;
}

// FUNCTION: 0x00596DF0
int GraphicsStructures::XMLToGff4Converter::ParseClothAttachmentType(ECBase::ECString *typeName)
{
    if (typeName->EqualsNoCase(L"CollidingShapes"))
    {
        return 1;
    }
    if (typeName->EqualsNoCase(L"Shape"))
    {
        return 2;
    }
    return typeName->EqualsNoCase(L"Vertex") ? 3 : 0;
}

// FUNCTION: 0x00596E40
int GraphicsStructures::XMLToGff4Converter::ParseCollisionGroup(const ECBase::ECString &groupName)
{
    if (groupName.EqualsNoCase("None"))
        return 0;
    if (groupName.EqualsNoCase("Particles"))
        return 1;
    if (groupName.EqualsNoCase("Cloth"))
        return 2;
    if (groupName.EqualsNoCase("Creatures"))
        return 3;
    bool controllers = groupName.EqualsNoCase("Controllers");
    return controllers ? 4 : 0;
}

// FUNCTION: 0x00597000
int GraphicsStructures::XMLToGff4Converter::ParseEmitterAttachmentType(ECBase::ECString *name)
{
    if (name->EqualsNoCase("AllShapes"))
        return 1;
    if (name->EqualsNoCase("Node"))
        return 2;
    if (name->EqualsNoCase("Shape"))
        return 3;
    bool parentCrust = name->EqualsNoCase("ParentCrust");
    return parentCrust ? 4 : 1;
}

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
GraphicsStructures::XMLNodeType __stdcall GraphicsStructures::ParseNodeType(const ECBase::ECString &nodeName)
{
    if (nodeName.EqualsNoCase(L"ModelHierarchy"))
        return XMLNodeType_ModelHierarchy;
    if (nodeName.EqualsNoCase(L"NodeMesh") || nodeName.EqualsNoCase(L"MeshHierarchy"))
        return XMLNodeType_NodeMesh;
    if (nodeName.EqualsNoCase(L"Node") || nodeName.EqualsNoCase(L"BoneHierarchy"))
        return XMLNodeType_Node;
    if (nodeName.EqualsNoCase(L"NodePointLight") || nodeName.EqualsNoCase(L"NodeLightHierarchy"))
        return XMLNodeType_NodePointLight;
    if (nodeName.EqualsNoCase(L"NodeAmbientLight"))
        return XMLNodeType_NodeAmbientLight;
    if (nodeName.EqualsNoCase(L"NodeLightProbe"))
        return XMLNodeType_NodeLightProbe;
    if (nodeName.EqualsNoCase(L"NodeEmitter"))
        return XMLNodeType_NodeEmitter;
    if (nodeName.EqualsNoCase(L"AgeMap"))
        return XMLNodeType_AgeMap;
    if (nodeName.EqualsNoCase(L"AgeMapElement"))
        return XMLNodeType_AgeMapElement;
    if (nodeName.EqualsNoCase(L"SpawnVolume"))
        return XMLNodeType_SpawnVolume;
    if (nodeName.EqualsNoCase(L"Flipbook"))
        return XMLNodeType_Flipbook;
    if (nodeName.EqualsNoCase(L"SplatParticle"))
        return XMLNodeType_SplatParticle;
    if (nodeName.EqualsNoCase(L"EmitterAttachments"))
        return XMLNodeType_EmitterAttachments;
    if (nodeName.EqualsNoCase(L"EmitterAttachment"))
        return XMLNodeType_EmitterAttachment;
    if (nodeName.EqualsNoCase(L"NodeTerrain"))
        return XMLNodeType_NodeTerrain;
    if (nodeName.EqualsNoCase(L"NodeCloth"))
        return XMLNodeType_NodeCloth;
    if (nodeName.EqualsNoCase(L"MeshGroup"))
        return XMLNodeType_MeshGroup;
    if (nodeName.EqualsNoCase(L"ClothAttachments"))
        return XMLNodeType_ClothAttachments;
    if (nodeName.EqualsNoCase(L"Attachment"))
        return XMLNodeType_Attachment;
    if (nodeName.EqualsNoCase(L"VertexMasses"))
        return XMLNodeType_VertexMasses;
    if (nodeName.EqualsNoCase(L"VertexFlags"))
        return XMLNodeType_VertexFlags;
    if (nodeName.EqualsNoCase(L"Translation"))
        return XMLNodeType_Translation;
    if (nodeName.EqualsNoCase(L"Rotation"))
        return XMLNodeType_Rotation;
    if (nodeName.EqualsNoCase(L"Scale"))
        return XMLNodeType_Scale;
    if (nodeName.EqualsNoCase(L"Attribute"))
        return XMLNodeType_Attribute;
    if (nodeName.EqualsNoCase(L"Export"))
        return XMLNodeType_Export;
    if (nodeName.EqualsNoCase(L"BoundingBox"))
        return XMLNodeType_BoundingBox;
    if (nodeName.EqualsNoCase(L"Data"))
        return XMLNodeType_Data;
    if (nodeName.EqualsNoCase(L"NodeCrustHierarchy"))
        return XMLNodeType_NodeCrustHierarchy;
    if (nodeName.EqualsNoCase(L"NodeUsePoint"))
        return XMLNodeType_NodeUsePoint;
    if (nodeName.EqualsNoCase(L"NodeSnaptoPoint"))
        return XMLNodeType_NodeSnaptoPoint;
    return nodeName.EqualsNoCase(L"NodeEmitterTarget") ? XMLNodeType_NodeEmitterTarget : XMLNodeType_None;
}

// FUNCTION: 0x00597A20
void Gff4::FlatRef::SetStructRefFieldById(unsigned int id, FlatRef *target)
{
    TemplateView local;
    SetStructRefField(GetTemplateView(&local)->FindFieldById(id), target);
}

// FUNCTION: 0x00597A60
void Gff4::FlatRef::SetDword4Field(Gff4::Field *field, const float *v)
{
    if (field)
    {
        // The file stores the four color components as raw 32-bit words.
        memcpy(GetFieldPtr(field), v, 4 * sizeof(float));
    }
}

// FUNCTION: 0x00597A90
void Gff4::FlatRef::SetFloat16Field(Field *field, float *matrix)
{
    if (field)
    {
        __m128 *p = static_cast<__m128 *>(GetFieldPtr(field));
        p[0] = _mm_load_ps(matrix);
        p[1] = _mm_load_ps(matrix + 4);
        p[2] = _mm_load_ps(matrix + 8);
        p[3] = _mm_load_ps(matrix + 12);
    }
}

// FUNCTION: 0x00597AD0
void Gff4::FlatRef::SetFloat4Field(Gff4::Field *field, const float *src)
{
    if (field)
    {
        float *p = static_cast<float *>(GetFieldPtr(field));
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        p[3] = src[3];
    }
}

// FUNCTION: 0x00597B00
void Physics::ClothMeshPrototype::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += sizeof(ClothMeshPrototype);
}

// FUNCTION: 0x00597B20
Physics::MemoryStream *GraphicsStructures::XMLToGff4Converter::CookClothMesh(MeshChunk *,
                                                                             std::vector<float> *vertexMasses,
                                                                             std::vector<unsigned int> *vertexFlags)
{
    Physics::ClothMeshPrototype desc;
    desc.numVertices = meshChunk->vertexCount;
    VertexElement *elements = meshChunk->vertexElements;
    desc.pointStrideBytes = GetVertexStride(elements);
    desc.points = meshChunk->vertexData;
    desc.numTriangles = static_cast<int>(meshChunk->indexCount) / 3;
    desc.triangleStrideBytes = meshChunk->indexFormat != 0 ? 4 : 2;
    desc.triangles = meshChunk->indexData;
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
    SetDwordFieldById(flatRef, Gff4::FieldId::MMHNodeAgeMapCount,
                      xmlNode->GetAttribute(L"Count", g_emptyString).WideToLong());
}

static inline Math::Color4f MakeColor(float r, float g, float b, float a)
{
    Math::Color4f color;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    return color;
}

// FUNCTION: 0x00598010
void GraphicsStructures::XMLToGff4Converter::ReadXMLAgeMapElement(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    Vector3f color;
    ParseVector3Text(xmlNode->GetAttribute(L"Color", g_emptyString), &color.x);
    Math::Color4f rgba =
        MakeColor(color.x, color.y, color.z, xmlNode->GetAttribute(L"Alpha", g_emptyString).WideToFloat());
    SetFloatFieldById(flatRef, Gff4::FieldId::MMHNodeAgeMapElementPercentLifeElapsed,
                      xmlNode->GetAttribute(L"PercentLifeElapsed", g_emptyString).WideToFloat());
    SetFloatFieldById(flatRef, Gff4::FieldId::MMHNodeAgeMapElementScaleX,
                      xmlNode->GetAttribute(L"XScale", g_emptyString).WideToFloat());
    SetFloatFieldById(flatRef, Gff4::FieldId::MMHNodeAgeMapElementScaleY,
                      xmlNode->GetAttribute(L"YScale", g_emptyString).WideToFloat());
    flatRef->SetDword4Field(flatRef->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeAgeMapElementColor),
                            &rgba.r);
}

// FUNCTION: 0x005982A0
void GraphicsStructures::XMLToGff4Converter::ReadXMLSpawnVolume(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString type(GetAttr(xmlNode, L"SpawnVolumeType", L"Mesh"));
    int kind = 0;
    Vector3f axis;
    Vector3f minCorner;
    Vector3f maxCorner;
    if (type.EqualsNoCase(L"Sphere") == 1)
    {
        kind = 1;
        SetFloatFieldById(flatRef, Gff4::FieldId::MMHNodeSpawnVolumeRadius,
                          GetAttr(xmlNode, L"Radius", L"1").WideToFloat());
    }
    else if (type.EqualsNoCase(L"Cylinder") == 1)
    {
        kind = 2;
        ParseVector3Text(GetAttr(xmlNode, L"Axis", L"0 0 1"), &axis.x);
        SetFloatFieldById(flatRef, Gff4::FieldId::MMHNodeSpawnVolumeRadius,
                          GetAttr(xmlNode, L"Radius", L"1").WideToFloat());
        SetFloatFieldById(flatRef, Gff4::FieldId::MMHNodeSpawnVolumeCylinderLength,
                          GetAttr(xmlNode, L"Length", L"1").WideToFloat());
        flatRef->SetVector4Field(
            flatRef->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeSpawnVolumeCylinderAxis), &axis.x);
    }
    else if (type.EqualsNoCase(L"Box") == 1)
    {
        kind = 3;
        ParseVector3Text(GetAttr(xmlNode, L"MinCorner", L"0 0 0"), &minCorner.x);
        ParseVector3Text(GetAttr(xmlNode, L"MaxCorner", L"1 1 1"), &maxCorner.x);
        flatRef->SetVector4FieldById(Gff4::FieldId::MMHNodeSpawnVolumeBoxMin, &minCorner.x);
        flatRef->SetVector4FieldById(Gff4::FieldId::MMHNodeSpawnVolumeBoxMax, &maxCorner.x);
    }
    SetByteFieldById(flatRef, Gff4::FieldId::MMHNodeSpawnVolumeType, kind);
    SetByteFieldById(flatRef, Gff4::FieldId::MMHNodeSpawnVolumeOptionsSpawnWithinVolume,
                     xmlNode->GetAttribute(L"SpawnWithinVolume", g_emptyString).WideToLong() != 0);
    SetByteFieldById(flatRef, Gff4::FieldId::MMHNodeSpawnVolumeOptionsInvertSpawnVolumeNorms,
                     xmlNode->GetAttribute(L"InvertSpawnVolumeNormals", g_emptyString).WideToLong() != 0);
    SetByteFieldById(flatRef, Gff4::FieldId::MMHNodeSpawnVolumeOptionsNormalsAsDirection,
                     xmlNode->GetAttribute(L"UseVolumeNormalsForDirection", g_emptyString).WideToLong() != 0);
}

// FUNCTION: 0x005988F0
void GraphicsStructures::XMLToGff4Converter::ReadXMLTranslation(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    Math::Vector4f value(0.0f, 0.0f, 0.0f, 1.0f);
    ParseVector4Text(xmlNode->GetText(), &value.x);
    flatRef->SetVector4Field(flatRef->GetTemplateView().FindFieldById(Gff4::FieldId::MMHTranslation), value);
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
    flatRef->SetFloat4Field(flatRef->GetTemplateView().FindFieldById(Gff4::FieldId::MMHRotation), v);
}

// FUNCTION: 0x00598A50
void GraphicsStructures::XMLToGff4Converter::ReadXMLScale(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    float scale;
    ParseFloatText(xmlNode->GetText(), &scale);
    SetFloatFieldById(flatRef, Gff4::FieldId::MMHScale, scale);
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

// FUNCTION: 0x00598CB0
void GraphicsStructures::XMLToGff4Converter::ReadXMLCollisionObject(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    ECBase::ECString densityText;
    densityText = node->GetAttribute(L"Density", g_emptyString);
    SetFloatFieldById(ref, Gff4::FieldId::MMHNodeCollisionObjDensity,
                      densityText.empty() ? 10.0f : densityText.WideToFloat());

    SetDwordFieldById(ref, Gff4::FieldId::MMHNodeCollisionObjType,
                      ParseCollisionObjectType(node->GetAttribute(L"Static", g_emptyString),
                                               node->GetAttribute(L"Kinematic", g_emptyString)));
    SetDwordFieldById(ref, Gff4::FieldId::MMHCollisionGroup,
                      ParseCollisionGroup(node->GetAttribute(L"CollisionGroup", g_emptyString)));
}

// FUNCTION: 0x00598ED0
void GraphicsStructures::XMLToGff4Converter::WriteVertexDeclaratorElement(VertexElement *e, Gff4::FlatRef *ref)
{
    Gff4::TemplateView buf;
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorStream),
                       &e->stream);
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorOffset),
                       &e->offset);
    unsigned int v = e->type;
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorDatatype), &v);
    v = e->usage;
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorUsage), &v);
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorUsageIndex),
                       &e->usageIndex);
    ref->SetDwordField(ref->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorMethod),
                       &e->method);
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
    flatRef->SetVector4Field(flatRef->GetTemplateView().FindFieldById(Gff4::FieldId::MMHShapeBoxDim), v);
    shapeVolume = Math::BoxVolume(v);
}

// FUNCTION: 0x00599130
void GraphicsStructures::XMLToGff4Converter::ReadXMLShapeCapsule(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    SetFloatFieldById(flatRef, Gff4::FieldId::MMHShapeRadius,
                      xmlNode->GetAttribute(L"Radius", g_emptyString).WideToFloat());
    SetFloatFieldById(flatRef, Gff4::FieldId::MMHShapeHeight,
                      xmlNode->GetAttribute(L"Height", g_emptyString).WideToFloat());
    shapeVolume = Math::CapsuleVolume(xmlNode->GetAttribute(L"Height", g_emptyString).WideToFloat(),
                                      xmlNode->GetAttribute(L"Radius", g_emptyString).WideToFloat());
}

// FUNCTION: 0x00599300
void GraphicsStructures::XMLToGff4Converter::ReadXMLShapeSphere(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    SetFloatFieldById(flatRef, Gff4::FieldId::MMHShapeRadius,
                      xmlNode->GetAttribute(L"Radius", g_emptyString).WideToFloat());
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

    SetFloatFieldById(flatRef, Gff4::FieldId::MMHJointDistanceMinDistance, minD);
    SetFloatFieldById(flatRef, Gff4::FieldId::MMHJointDistanceMaxDistance, maxD);
    flatRef->SetVector4Field(flatRef->GetTemplateView().FindFieldById(Gff4::FieldId::MMHJointDistanceSpring),
                             &spring.x);
    SetDwordFieldById(flatRef, Gff4::FieldId::MMHJointDistanceDistanceFlags, flags);
}

// FUNCTION: 0x005996E0
Physics::MemoryStream *GraphicsStructures::XMLToGff4Converter::CookPHYMeshShape(std::vector<float> *vertexList,
                                                                                std::vector<unsigned int> *indexList,
                                                                                bool convex, int heightFieldAxis,
                                                                                float heightFieldExtent)
{
    using namespace Physics;
    MemoryStream *stream = new MemoryStream;
    if (!stream)
        return 0;

    if (convex)
    {
        ConvexShapePrototype shape;
        SetCookSource(shape, *vertexList, *indexList);
        PhysicsManager::Get()->CookConvexMesh(&shape, stream);
        shape.triangles = 0;
        shape.points = 0;
        PhysicsManager *manager = PhysicsManager::Get();
        NxConvexShapeDesc desc;
        desc.meshData = manager->sdk->createConvexMesh(stream->MakeReadStream());
    }
    else
    {
        MeshShapePrototype shape;
        SetCookSource(shape, *vertexList, *indexList);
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

// FUNCTION: 0x00599C40 ECBase::ECDynArray<ECBase::ECString>::Begin

// The checked lower_bound iterator is built inline from the tree's node search.
// FUNCTION: 0x00599C90 std::_Tree<std::_Tmap_traits<ECBase::ECString,Gff4::FlatRef,std::less<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,Gff4::FlatRef> >,0> >::_Lbound

// FUNCTION: 0x00599DB0 ECBase::ECDynArray<enum GraphicsStructures::XMLNodeType>::Back
// FUNCTION: 0x00599E80
GraphicsStructures::XMLNodeType GraphicsStructures::XMLToGff4Converter::GetCurrentNodeType()
{
    return nodeStack.Back();
}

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
    flatRef->SetVector4Field(flatRef->GetTemplateView().FindFieldById(Gff4::FieldId::MMHBoundingBoxMin), hi);
    flatRef->SetVector4Field(flatRef->GetTemplateView().FindFieldById(Gff4::FieldId::MMHBoundingBoxMax), lo);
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

    SetDwordFieldById(ref, Gff4::FieldId::MMHJoint6dofXMotion, xMotion);
    SetDwordFieldById(ref, Gff4::FieldId::MMHJoint6dofYMotion, yMotion);
    SetDwordFieldById(ref, Gff4::FieldId::MMHJoint6dofZMotion, zMotion);
    SetDwordFieldById(ref, Gff4::FieldId::MMHJoint6dofSwing1Motion, swing1Motion);
    Gff4::TemplateView swingView;
    ref->SetDwordField(ref->GetTemplateView(&swingView)->FindFieldById(Gff4::FieldId::MMHJoint6dofSwing2Motion),
                       &swing2Motion);
    SetDwordFieldById(ref, Gff4::FieldId::MMHJoint6dofTwistMotion, twistMotion);

    WriteJointLimit(ref, Gff4::FieldId::MMHJoint6dofLinearLimit, linearLimit);
    WriteJointLimit(ref, Gff4::FieldId::MMHJoint6dofSwing1Limit, swing1Limit);
    WriteJointLimit(ref, Gff4::FieldId::MMHJoint6dofSwing2Limit, swing2Limit);
    WriteJointLimit(ref, Gff4::FieldId::MMHJoint6dofTwistLimitLow, twistLow);
    WriteJointLimit(ref, Gff4::FieldId::MMHJoint6dofTwistLimitHigh, twistHigh);
    ref->SetFloat4Field(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHJoint6dofDriveOrientation),
                        &driveOrientation.x);
    WriteJointDrive(ref, Gff4::FieldId::MMHJoint6dofDriveXDriveType, xDrive);
    WriteJointDrive(ref, Gff4::FieldId::MMHJoint6dofDriveYDriveType, yDrive);
    WriteJointDrive(ref, Gff4::FieldId::MMHJoint6dofDriveZDriveType, zDrive);
    WriteJointDrive(ref, Gff4::FieldId::MMHJoint6dofDriveSwingDriveType, swingDrive);
    WriteJointDrive(ref, Gff4::FieldId::MMHJoint6dofDriveTwistDriveType, twistDrive);
    WriteJointDrive(ref, Gff4::FieldId::MMHJoint6dofDriveSlerpDriveType, slerpDrive);

    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHJoint6dofDrivePosition), &drivePos.x);
    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHJoint6dofDriveLinearVelocity),
                         &driveLinVel.x);
    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHJoint6dofDriveAngularVelocity),
                         &driveAngVel.x);

    SetFloatFieldById(ref, Gff4::FieldId::MMHJoint6dofProjectionDistance, projDist);
    SetFloatFieldById(ref, Gff4::FieldId::MMHJoint6dofProjectionAngle, projAngle);
    SetFloatFieldById(ref, Gff4::FieldId::MMHJoint6dofGearRatio, gearRatio);

    SetDwordFieldById(ref, Gff4::FieldId::MMHJoint6dofProjectionMode, projMode);
    SetDwordFieldById(ref, Gff4::FieldId::MMHJoint6dofD6Flags, d6Flags);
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

        ref->SetVector4Field(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHJointPulleyPulley1), &pulley1.x);
        ref->SetVector4Field(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHJointPulleyPulley2), &pulley2.x);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointPulleyDistance, distance);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointPulleyStiffness, stiffness);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointPulleyRatio, ratio);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointPulleyMotorVelTarget, limit);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointPulleyMotorMaxForce, force);
        unsigned char motorOn = motorFlag != 0;
        SetByteFieldById(ref, Gff4::FieldId::MMHJointPulleyMotorFreeSpin, motorOn);
        SetDwordFieldById(ref, Gff4::FieldId::MMHJointPulleyPulleyFlags, flags);
    }
}

static inline void SetVectorField(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetVector4Field(out->GetTemplateView().FindFieldById(id), v);
}

// x, y and z only, as Vector3f's copy constructor.
static inline void CopyXYZ(Math::Vector4f &out, const Vector3f &in)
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
    Math::Vector4f high;
    Math::Vector4f low;
    CopyXYZ(low, Vector3f::UnitZ());
    CopyXYZ(high, Vector3f::UnitZ());
    stream.ResetWideStringStream(node->GetAttribute(L"Limit", g_emptyString));
    ReadVector3FromStream(&stream, &low.x);
    ReadVector3FromStream(&stream, &high.x);
    float velocity;
    float distance;
    float force;
    force = g_jointLimitInfinity;
    velocity = 0;
    unsigned char freeSpin = 0;
    stream.ResetWideStringStream(node->GetAttribute(L"Motor", g_emptyString));
    ReadFloatFromStream(&stream.stream, &force);
    ReadFloatFromStream(&stream.stream, &velocity);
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
            distance = 1.0f;
        else
            distance = text.WideToFloat();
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
        SetVectorField(ref, Gff4::FieldId::MMHJointRevoluteLimitLow, &low.x);
        SetVectorField(ref, Gff4::FieldId::MMHJointRevoluteLimitHigh, &high.x);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointRevoluteProjectionDistance, distance);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointRevoluteProjectionAngle, angle);
    }
    {
        unsigned modeValue = mode;
        SetDwordFieldById(ref, Gff4::FieldId::MMHJointRevoluteProjectionMode, modeValue);
        SetVectorField(ref, Gff4::FieldId::MMHJointRevoluteSpring, &spring.x);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointRevoluteMotorVelTarget, force);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointRevoluteMotorMaxForce, velocity);
        unsigned char freeSpinOn = freeSpin != 0;
        SetByteFieldById(ref, Gff4::FieldId::MMHJointRevoluteMotorFreeSpin, freeSpinOn);
        SetDwordFieldById(ref, Gff4::FieldId::MMHJointRevoluteRevoluteFlags, flags);
    }
}

// FUNCTION: 0x0059C740
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointSpherical(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    ECBase::ECString text;
    Math::Vector4f jointSpring;
    Math::Vector4f swingAxis;
    Math::Vector4f swingLimit;
    Math::Vector4f swingSpring;
    Math::Vector4f twistSpring;
    unsigned int mode;
    float distance;
    text = node->GetAttribute(L"JointSpring", g_emptyString);
    jointSpring.x = 0.0f;
    jointSpring.y = 0.0f;
    jointSpring.z = 0.0f;
    if (text.empty())
        jointSpring.v = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &jointSpring.x);
    text = node->GetAttribute(L"ProjectionDistance", g_emptyString);
    if (text.empty())
        distance = 1.0f;
    else
        distance = text.WideToFloat();
    text = node->GetAttribute(L"SwingAxis", g_emptyString);
    swingAxis.x = 0.0f;
    swingAxis.y = 0.0f;
    swingAxis.z = 0.0f;
    if (text.empty())
        swingAxis.v = Vector3f::UnitZ().simd;
    else
        ParseVector3Text(text, &swingAxis.x);
    text = node->GetAttribute(L"SwingLimit", g_emptyString);
    swingLimit.x = 0.0f;
    swingLimit.y = 0.0f;
    swingLimit.z = 0.0f;
    if (text.empty())
        swingLimit.v = Vector3f::UnitZ().simd;
    else
        ParseVector3Text(text, &swingLimit.x);
    text = node->GetAttribute(L"SwingSpring", g_emptyString);
    swingSpring.x = 0.0f;
    swingSpring.y = 0.0f;
    swingSpring.z = 0.0f;
    if (text.empty())
        swingSpring.v = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &swingSpring.x);
    text = node->GetAttribute(L"TwistSpring", g_emptyString);
    twistSpring.x = 0.0f;
    twistSpring.y = 0.0f;
    twistSpring.z = 0.0f;
    if (text.empty())
        twistSpring.v = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &twistSpring.x);
    WideStringStream stream;
    Math::Vector4f twistLow;
    Math::Vector4f twistHigh;
    CopyXYZ(twistLow, Vector3f::UnitZ());
    CopyXYZ(twistHigh, Vector3f::UnitZ());
    stream.ResetWideStringStream(node->GetAttribute(L"TwistLimit", g_emptyString));
    ReadVector3FromStream(&stream, &twistLow.x);
    ReadVector3FromStream(&stream, &twistHigh.x);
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
    SetVectorField(ref, Gff4::FieldId::MMHJointSphericalSwingAxis, &swingAxis.x);
    SetFloatFieldById(ref, Gff4::FieldId::MMHJointSphericalProjectionDistance, distance);
    SetVectorField(ref, Gff4::FieldId::MMHJointSphericalTwistLimitLow, &twistLow.x);
    SetVectorField(ref, Gff4::FieldId::MMHJointSphericalTwistLimitHigh, &twistHigh.x);
    SetVectorField(ref, Gff4::FieldId::MMHJointSphericalSwingLimit, &swingLimit.x);
    SetVectorField(ref, Gff4::FieldId::MMHJointSphericalTwistSwing, &twistSpring.x);
    SetVectorField(ref, Gff4::FieldId::MMHJointSphericalSwingSpring, &swingSpring.x);
    SetVectorField(ref, Gff4::FieldId::MMHJointSphericalJointSpring, &jointSpring.x);
    {
        unsigned int projectionMode = mode;
        SetDwordFieldById(ref, Gff4::FieldId::MMHJointSphericalProjectionMode, projectionMode);
    }
    SetDwordFieldById(ref, Gff4::FieldId::MMHJointSphericalSphereFlags, flags);
}

// FUNCTION: 0x0059D180
template <> Gff4::FlatRef &WStringMap<Gff4::FlatRef>::operator[](const ECBase::ECString &key)
{
    Map::iterator where = map.lower_bound(key);
    // VC8 map::operator[] compares the stored node key before dereferencing the checked iterator.
    if (where == map.end() || map.key_comp()(key, where._Mynode()->_Myval.first))
        where = map.insert(where, Map::value_type(key, GraphicsStructures::NullRef()));
    return where->second;
}

// FUNCTION: 0x0059D260 ECBase::ECDynArray<GraphicsStructures::StreamData *>::DeleteAll

// FUNCTION: 0x0059D380
void GraphicsStructures::XMLToGff4Converter::PushNodeType(const ECBase::ECString &name)
{
    nodeStack.push_back(ParseNodeType(name));
}

// FUNCTION: 0x0059D3B0 WStringMap<Gff4::FlatRef>::WStringMap
// The default value is cleared before it is assigned (FlatRef's own constructor leaves it alone).
template <> __declspec(noinline) WStringMap<Gff4::FlatRef>::WStringMap(Gff4::FlatRef v)
{
    defaultValue.file = 0;
    defaultValue = v;
}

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

// FUNCTION: 0x0059D4A0
int Gff4::FlatFile::AppendUShortArray(unsigned int count, const unsigned short *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(2, 2, src, true, count);
    refs.insert(RefMap::value_type(r, 0x80000002));
    return r;
}

// FUNCTION: 0x0059D500
int Gff4::FlatFile::AppendVector3Array(unsigned int count, const Vector3f *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(0x10, 0x10, src, true, count);
    refs.insert(RefMap::value_type(r, 0x8000000a));
    return r;
}

static inline unsigned int AppendSpawnVectors(Gff4::FlatFile *file, GraphicsStructures::Array<Vector3f> &vectors)
{
    return file->AppendVector3Array(vectors.size, &vectors[0]);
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
            SetByteFieldById(dstRef, Gff4::FieldId::MMHDataIsIndexStream, b);
            d = stream->indexType;
            SetDwordFieldById(dstRef, Gff4::FieldId::MMHDataType, d);
            d = stream->count;
            SetDwordFieldById(dstRef, Gff4::FieldId::MMHDataCount, d);
            d = stream->primitiveType;
            SetDwordFieldById(dstRef, Gff4::FieldId::MMHDataPrimitiveType, d);

            unsigned short *src = stream->indices.GetOrDefault(0);
            unsigned int count = stream->count;
            Gff4::FlatFile *file = dstRef->file;
            unsigned int off = file->AppendUShortArray(count, src);
            dstRef->SetOffsetField(FindTemplateField(dstRef, 8), off);
            return;
        }
    }
    else if (stream->kind == 2 && (stream->elementType == 2 || stream->count - (stream->count / 3) * 3 == 0))
    {
        b = 0;
        SetByteFieldById(dstRef, Gff4::FieldId::MMHDataIsIndexStream, b);
        d = stream->semantic;
        SetDwordFieldById(dstRef, Gff4::FieldId::MMHDataSemantic, d);
        d = stream->elementType;
        SetDwordFieldById(dstRef, Gff4::FieldId::MMHDataType, d);
        d = stream->count;
        SetDwordFieldById(dstRef, Gff4::FieldId::MMHDataCount, d);
        b = stream->instance;
        SetByteFieldById(dstRef, Gff4::FieldId::MMHDataInstanced, b);
        b = stream->looping;
        SetByteFieldById(dstRef, Gff4::FieldId::MMHDataLooping, b);
        d = stream->frequency;
        SetDwordFieldById(dstRef, Gff4::FieldId::MMHDataFrequency, d);

        Array<Vector3f> arr(0);
        // The scalar stream stores a contiguous sequence of XYZ triples.
        const float *p = stream->points.Begin();
        if (p != stream->points.End())
        {
            do
            {
                Vector3f v(p[0], p[1], p[2]);
                arr.PushBack(v);
                p += 3;
            } while (p != stream->points.End());
        }
        unsigned int off = AppendSpawnVectors(dstRef->file, arr);
        dstRef->SetOffsetField(FindTemplateField(dstRef, 0x10), off);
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
        SetDwordFieldById(flatRef, Gff4::FieldId::MMHShapeMeshShapeFlags, meshFlags);
        SetDwordFieldById(flatRef, Gff4::FieldId::MMHShapeMeshHeightFieldAxis, heightAxis);
        SetFloatFieldById(flatRef, Gff4::FieldId::MMHShapeMeshHeightFieldExtent, heightExtent);
    }
    if (f9d && f9c)
    {
        Physics::MemoryStream *s = CookPHYMeshShape(&v05c, &v06c, false, heightAxis, heightExtent);
        if (s != 0)
        {
            Physics::MemoryReadStream buf = s->MakeReadStream();
            Gff4::FlatFile *file = flatRef->file;
            unsigned int offset = file->AppendByteArray(buf.length, buf.data);
            flatRef->SetOffsetFieldById(Gff4::FieldId::MMHShapeCookedDataStream, offset);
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

    StringListRegistration(RefMap &refs, unsigned int offset) : entry(offset, 0x8000000e), result(refs.insert(entry))
    {
    }
};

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
            flatRef->SetOffsetFieldById(Gff4::FieldId::MMHShapeCookedDataStream, offset);
            delete s;
        }
    }
    v05c.clear();
    v06c.clear();
    f9c = false;
    f9d = false;
}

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
        FlatListRef &ref = *::new (&registration) FlatListRef;
        ref.file = this;
        ref.offset = offset;
        for (unsigned int index = 0; index < count; ++index)
            ref.SetStringElement(index, strings[index].c_str());
    }
    return offset;
}

// FUNCTION: 0x0059DD60
void GraphicsStructures::XMLToGff4Converter::ReadXMLData(XML_Document_Node *node, Gff4::FlatRef *out)
{
    StreamData *stream = ReadXMLStreamData(node);
    if (stream != 0)
    {
        PopNodeType();
        if (GetCurrentNodeType() == XMLNodeType_SpawnVolume)
        {
            StoreSpawnVolumeData(stream, out);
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
    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    if (flag)
    {
        out->SetStringField(Gff4::FieldId::MMHModelHierarchyModelDataName,
                            &node->GetAttribute(L"ModelDataName", g_emptyString));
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
        unsigned int list = file->CreateStringList(count, meshes.Begin());
        SetOffsetById(out, Gff4::FieldId::MMHModelMeshNameList, list);
        out->SetStringField(Gff4::FieldId::MMHFacialAnimationBlueprintName,
                            &node->GetAttribute(L"FXActorName", g_emptyString));
        SetDwordFieldById(out, Gff4::FieldId::MMHTotalBones, boneIndexCount);
        if (GetAttr(node, "UseRemoteMaterial", L"0").WideToLong() != 0)
        {
            Vector3f xyz(0.0f, 0.0f, 0.0f);
            ParseVector3Text(GetAttr(node, L"RemoteMaterialTintColor", L"1 1 1 1"), &xyz.x);
            SetVectorFieldById(out, Gff4::FieldId::MMHRemoteMaterialTint, Math::Vector4f(xyz.x, xyz.y, xyz.z, 1.0f));
            out->SetStringField(Gff4::FieldId::MMHRemoteMaterialDecalName,
                                &node->GetAttribute(L"RemoteMaterialDecalName", g_emptyString));
            SetFloatFieldById(out, Gff4::FieldId::MMHRemoteMaterialFresnelFalloff,
                              GetAttr(node, L"RemoteMaterialFresnelFalloff", L"0").WideToFloat());
            SetByteFieldById(out, Gff4::FieldId::MMHRemoteMaterialInvertFresnel,
                             GetAttr(node, L"RemoteMaterialInvertFresnel", L"0").WideToLong() != 0);
            SetFloatFieldById(out, Gff4::FieldId::MMHRemoteMaterialAlpha,
                              GetAttr(node, L"RemoteMaterialAlpha", L"1").WideToFloat());
        }
        ECBase::ECString presim(node->GetAttribute(L"PreSimulateTime", g_emptyString));
        if (presim.length())
            SetFloatFieldById(out, Gff4::FieldId::MMHEmitterPresimulateTime, presim.WideToFloat());
        {
            unsigned int index = 0;
            WStringMap<Gff4::FlatRef>::Iterator it;
            for (l0d4.Begin(it); it.valid; l0d4.Next(it), ++index)
                SetDwordFieldById(&l0d4.Value(it), Gff4::FieldId::MMHExportControllerIndex, index);
            SetDwordFieldById(out, Gff4::FieldId::MMHTotalExports, index);
        }
    }
}

// FUNCTION: 0x0059E5F0
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeMesh(XML_Document_Node *node, Gff4::FlatRef *out, bool flag)
{
    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    if (!flag)
        return;
    ECBase::ECString &bones = node->GetAttribute(L"BonesUsed", g_emptyString);
    if (!bones.empty())
    {
        wchar_t *cursor = &bones[0];
        ECBase::ECDynArray<unsigned int> values(0);
        while (*cursor)
        {
            unsigned int v = wcstol(cursor, &cursor, 10);
            values.push_back(v);
        }
        unsigned int offset = out->file->AppendUIntArray(values.size(), values.size() ? &*values.begin() : 0);
        out->SetOffsetField(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHMeshBonesUsed), offset);
    }
    ECBase::ECString mesh(node->GetAttribute(L"MeshName", g_emptyString));
    if (mesh.length() > 0)
        out->SetStringField(Gff4::FieldId::MMHNodeMeshName, &mesh);
    out->SetStringField(Gff4::FieldId::MMHMeshGroupName, &node->GetAttribute(L"MeshGroupName", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHID, &node->GetAttribute(L"ID", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialObject, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialLibrary, &node->GetAttribute(L"MaterialLibrary", g_emptyString));
    out->SetByteFieldById(Gff4::FieldId::MMHMeshCastRuntimeShadow,
                          GetAttr(node, L"CastRuntimeShadow", "1").WideToLongSigned() != 0);
    out->SetByteFieldById(Gff4::FieldId::MMHMeshCastBakedShadow,
                          GetAttr(node, L"CastBakedShadow", "1").WideToLongSigned() != 0);
    out->SetByteFieldById(Gff4::FieldId::MMHMeshReceiveRuntimeShadow,
                          GetAttr(node, L"ReceiveRuntimeShadow", "1").WideToLongSigned() != 0);
    out->SetByteFieldById(Gff4::FieldId::MMHMeshReceiveBakedShadow,
                          GetAttr(node, L"ReceiveBakedShadow", "1").WideToLongSigned() != 0);
    out->SetByteFieldById(Gff4::FieldId::MMHMeshCutAway,
                          node->GetAttribute(L"CutAway", g_emptyString).WideToLongSigned() != 0);
    out->SetByteFieldById(Gff4::FieldId::MMHMeshPunchThrough,
                          node->GetAttribute(L"PunchThrough", g_emptyString).WideToLongSigned() != 0);
    out->SetByteFieldById(Gff4::FieldId::MMHUseVariationTint,
                          node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0);
    out->SetByteFieldById(Gff4::FieldId::MMHMeshDefaultHidden,
                          node->GetAttribute(L"DefaultHidden", g_emptyString).WideToLongSigned() != 0);
    unsigned char value = GetAttr(node, L"IsVFXMesh", L"0").WideToLongSigned() != 0;
    if (value > 0)
    {
        float color[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        ParseVector4Text(GetAttr(node, L"MaterialColor", "1 1 1 1"), color);
        out->SetDword4Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHMeshMaterialColor), color);
    }
    SetByteFieldById(out, Gff4::FieldId::MMHMeshIsVFXMesh, value);
}

// FUNCTION: 0x0059EEC0
void GraphicsStructures::XMLToGff4Converter::ReadXMLNode(XML_Document_Node *node, Gff4::FlatRef *out, bool flag)
{
    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    ECBase::ECString material(node->GetAttribute(L"SoundMaterialType", g_emptyString));
    const int value = material.WideToLong();
    SetNumericByteFieldById(out, Gff4::FieldId::MMHNodeSoundMaterial, value);
    if (flag)
    {
        const ECBase::ECString &indexAttr = node->GetAttribute(L"Index", g_emptyString);
        const ECBase::ECString &boneAttr = node->GetAttribute(L"BoneIndex", g_emptyString);
        unsigned int idx = -1;
        if (!indexAttr.empty())
        {
            idx = indexAttr.WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= boneIndexCount)
                n = boneIndexCount;
            boneIndexCount = n;
        }
        if (!boneAttr.empty())
        {
            idx = boneAttr.WideToLongSigned();
            unsigned int n = idx + 1;
            if (n <= boneIndexCount)
                n = boneIndexCount;
            boneIndexCount = n;
        }
        SetDwordFieldById(out, Gff4::FieldId::MMHBoneIndex, idx);
    }
}

// FUNCTION: 0x0059F100
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeWeapontrail(XML_Document_Node *node, Gff4::FlatRef *out)
{
    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialObject, &node->GetAttribute(L"MaterialObject", g_emptyString));
    SetFloatFieldById(out, Gff4::FieldId::MMHWeapontrailSegmentLength,
                      node->GetAttribute(L"SegmentLength", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHWeapontrailDuration,
                      node->GetAttribute(L"Duration", g_emptyString).WideToFloat());
    SetByteFieldById(out, Gff4::FieldId::MMHUseVariationTint,
                     node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0);
}

// FUNCTION: 0x0059F320
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeLight(XML_Document_Node *node, Gff4::FlatRef *out, bool flag)
{
    {
        Vector3f color;
        ParseVector3Text(node->GetAttribute(L"Color", g_emptyString), &color.x);
        Math::Color4f rgba = MakeColor(color.x, color.y, color.z, 1.0f);
        out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
        ECBase::ECString *idStr = &node->GetAttribute(L"ID", g_emptyString);
        if (idStr->size() != 0)
        {
            unsigned int id = idStr->WideToLongSigned();
            SetDwordFieldById(out, Gff4::FieldId::MMHID, id);
        }
        out->SetDword4Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodePointLightColor), &rgba.r);
    }
    SetFloatFieldById(out, Gff4::FieldId::MMHNodePointLightRadius,
                      node->GetAttribute(L"Radius", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodePointLightIntensityVariation,
                      node->GetAttribute(L"IntensityVariation", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodePointLightIntensityPeriod,
                      node->GetAttribute(L"IntensityPeriod", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodePointLightIntensityPeriodDelta,
                      node->GetAttribute(L"IntensityPeriodDelta", g_emptyString).WideToFloat());
    SetByteFieldById(out, Gff4::FieldId::MMHNodePointLightIsStatic,
                     flag ? true : node->GetAttribute(L"IsStatic", g_emptyString).WideToLongSigned() != 0);
    SetNumericByteFieldById(out, Gff4::FieldId::MMHNodeLightAffectDomain,
                            node->GetAttribute(L"AffectsDomain", g_emptyString).WideToLongSigned());
    SetByteFieldById(out, Gff4::FieldId::MMHUseVariationTint,
                     node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0);
    SetNumericByteFieldById(out, Gff4::FieldId::MMHNodeLightVersion,
                            node->GetAttribute(L"Version", g_emptyString).WideToLongSigned());
    ECBase::ECString *occ = &node->GetAttribute(L"CanBeOccluded", g_emptyString);
    if (occ->size() == 0)
    {
        SetByteFieldById(out, Gff4::FieldId::MMHLightCanBeOccluded, 0);
    }
    else
    {
        SetByteFieldById(out, Gff4::FieldId::MMHLightCanBeOccluded, occ->WideToLongSigned() != 0);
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
    Math::Color4f rgba = MakeColor(color[0], color[1], color[2], 1.0f);
    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    out->SetDword4Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeAmbientLightColor), &rgba.r);
    SetByteFieldById(out, Gff4::FieldId::MMHUseVariationTint,
                     node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0);
}

// FUNCTION: 0x0059FA80
void GraphicsStructures::XMLToGff4Converter::ReadXMLReflectionMap(XML_Document_Node *node, Gff4::FlatRef *out)
{
    out->SetStringField(Gff4::FieldId::EnvLightProbeEnvMap, &node->GetAttribute("ResName", g_emptyString));
}

// FUNCTION: 0x0059FB00
void GraphicsStructures::XMLToGff4Converter::ReadXMLIrradianceMap(XML_Document_Node *node, Gff4::FlatRef *out)
{
    __declspec(align(16)) float mtx[16];
    out->SetStringField(Gff4::FieldId::MMHLightprobeIrradianceRes, &node->GetAttribute("ResName", g_emptyString));
    ParseMatrix4Text(GetAttr(node, L"MatrixRed", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"), mtx);
    out->SetFloat16Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHLightProbeIrradianceRed), mtx);
    ParseMatrix4Text(GetAttr(node, L"MatrixGreen", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"), mtx);
    out->SetFloat16Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHLightProbeIrradianceGreen), mtx);
    ParseMatrix4Text(GetAttr(node, L"MatrixBlue", L"0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"), mtx);
    out->SetFloat16Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHLightProbeIrradianceBlue), mtx);
}

// FUNCTION: 0x0059FD70
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeEmitter(XML_Document_Node *node, Gff4::FlatRef *out)
{
    float spawnSpread[2];
    float movementSpread[2];
    ParseFloatsText(node->GetAttribute(L"SpawnSpread", g_emptyString), 2, &spawnSpread[0]);
    ParseFloatsText(node->GetAttribute(L"MovementSpread", g_emptyString), 2, &movementSpread[0]);

    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialObject, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialLibrary, &node->GetAttribute(L"MaterialLibrary", g_emptyString));

    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitBirthRate,
                      node->GetAttribute(L"Birthrate", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitBirthRateRange,
                      node->GetAttribute(L"BirthrateRange", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitLife, node->GetAttribute(L"Life", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitLifeRange,
                      node->GetAttribute(L"LifeRange", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitScaleRange,
                      node->GetAttribute(L"ScaleRange", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitInitialSpeed,
                      node->GetAttribute(L"InitialSpeed", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitInitialSpeedRange,
                      node->GetAttribute(L"InitialSpeedRange", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitAcceleration,
                      node->GetAttribute(L"Acceleration", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitGravityMultiplier,
                      node->GetAttribute(L"GravityMultiplier", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitInitialRotation,
                      node->GetAttribute(L"InitialRotation", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitInitialRotationRange,
                      node->GetAttribute(L"InitialRotationRange", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitInitialRotationSpeed,
                      node->GetAttribute(L"InitialRotationSpeed", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitInitialRotationSpeedRange,
                      node->GetAttribute(L"InitialRotationSpeedRange", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitRotationalAcceleration,
                      node->GetAttribute(L"RotationalAcceleration", g_emptyString).WideToFloat());

    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitSpawnSpreadX, spawnSpread[0]);
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitSpawnSpreadY, spawnSpread[1]);
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitMovementSpreadX, movementSpread[0]);
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitMovementSpreadY, movementSpread[1]);

    out->SetStringField(Gff4::FieldId::MMHEmitterTargetName, &node->GetAttribute(L"TargetName", g_emptyString));
    SetFloatFieldById(out, Gff4::FieldId::MMHEmitterTargetAttraction,
                      node->GetAttribute(L"TargetAttraction", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHEmitterTargetRadius,
                      node->GetAttribute(L"TargetRadius", g_emptyString).WideToFloat());

    SetDwordFieldById(out, Gff4::FieldId::MMHNodeEmitOrientationBehavior,
                      ParseOrientationBehavior(&node->GetAttribute(L"OrientationBehaviour", g_emptyString)));
    SetDwordFieldById(out, Gff4::FieldId::MMHNodeEmitParticleInheritance,
                      ParseParticleInheritance(&node->GetAttribute(L"ParticleInheritance", g_emptyString)));
    SetNumericByteFieldById(out, Gff4::FieldId::MMHNodeEmitType,
                            ParseEmitterType(&node->GetAttribute(L"EmitterType", g_emptyString)));

    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsBirthrateInParticlesPerMeter,
                     node->GetAttribute(L"BirthrateInParticlesPerMeter", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsParticlesAffectedByWind,
                     node->GetAttribute(L"ParticlesAffectedByWind", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsParticlesFollowPath,
                     node->GetAttribute(L"ParticlesFollowPath", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsLinkParticlesTogether,
                     node->GetAttribute(L"LinkParticlesTogether", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsUpdateOnlyWhenVisible,
                     node->GetAttribute(L"UpdateOnlyWhenVisible", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsEnableParticleCollisions,
                     node->GetAttribute(L"EnableParticleCollisions", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsInheritVelocityInsteadOfPos,
                     node->GetAttribute(L"InheritVelocityInsteadOfPosition", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHEmitterSpawnDirectionTracksTarget,
                     node->GetAttribute(L"SpawnDirectionTracksTarget", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHEmitterKillParticleWhenTargetHit,
                     node->GetAttribute(L"KillParticleWhenTargetHit", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHEmitterIsPhysicsEmitter,
                     node->GetAttribute(L"PhysicsEmitter", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHEmitterIsPhysicsObjectSpawnEmitter,
                     node->GetAttribute(L"PhysicsObjectSpawn", g_emptyString).WideToLongSigned() != 0);

    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsBounciness,
                      node->GetAttribute(L"Bounciness", g_emptyString).WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsFriction,
                      node->GetAttribute(L"Friction", g_emptyString).WideToFloat());
    out->SetStringField(Gff4::FieldId::MMHNodeEmitMeshParticleModelName,
                        &node->GetAttribute(L"MeshParticleModel", g_emptyString));

    SetFloatFieldById(out, Gff4::FieldId::MMHNodeInvEmitterMovementSpreadUpdateDelay,
                      GetAttr(node, L"InvMovementSpreadUpdateDelay", L"1000").WideToFloat());
    SetDwordFieldById(out, Gff4::FieldId::MMHNodeEmitUvDistributionSize,
                      GetAttr(node, L"UVDistributionSize", L"1").WideToLongSigned());

    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitIgnoreDistortion,
                     node->GetAttribute(L"IgnoreDistortion", g_emptyString).WideToLongSigned() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitCanParticlesSplat,
                     node->GetAttribute(L"SplatEmitter", g_emptyString).WideToLongSigned() != 0);
    SetNumericByteFieldById(out, Gff4::FieldId::MMHNodeEmitLod,
                            node->GetAttribute(L"LOD", g_emptyString).WideToLongSigned());

    Math::Vector4f axis(0.0f, 0.0f, 0.0f);
    ParseVector3Text(GetAttr(node, L"MeshParticleUpAxis", L"0 0 1"), &axis.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeEmitMeshParticleUpAxis), &axis.x);

    ParseVector3Text(GetAttr(node, L"MeshParticleRollAxis", L"1 0 0"), &axis.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeEmitMeshParticleRollAxis), &axis.x);

    Math::Vector4f worldAccel(0.0f, 0.0f, 0.0f);
    ParseVector3Text(GetAttr(node, L"WorldAxisAcceleration", L"0 0 0"), &worldAccel.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeEmitWorldAxisAcceleration),
                         &worldAccel.x);

    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitOptionsObjectSpaceAcceleration,
                     node->GetAttribute(L"ObjectSpaceAcceleration", g_emptyString).WideToLongSigned() != 0);

    Math::Vector4f colorMult(0.0f, 0.0f, 0.0f, 0.0f);
    ParseVector4Text(GetAttr(node, L"AgeMapColorMultiplier", "1 1 1 1"), &colorMult.x);
    out->SetDword4Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeEmitAgemapColorMultiplier),
                        &colorMult.x);

    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitAgemapScalexMultiplier,
                      GetAttr(node, L"AgeMapScaleXMultiplier", "1").WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitAgemapScaleyMultiplier,
                      GetAttr(node, L"AgeMapScaleYMultiplier", "1").WideToFloat());

    unsigned int rows = node->GetAttribute(L"FlipbookRows", g_emptyString).WideToLong();
    unsigned int columns = node->GetAttribute(L"FlipbookColumns", g_emptyString).WideToLong();
    unsigned int flipType = ParseFlipbookType(&node->GetAttribute(L"FlipbookType", g_emptyString));

    if (rows > 255)
    {
        rows = 1;
    }
    if (columns > 255)
    {
        columns = 1;
    }
    if (flipType > 255)
    {
        flipType = 0;
    }
    if (rows == 1 && columns == 1 && flipType == 1)
    {
        flipType = 0;
    }

    SetFloatFieldById(out, Gff4::FieldId::MMHFlipbookFramesPerSecond,
                      node->GetAttribute(L"FramesPerSecond", g_emptyString).WideToFloat());
    SetNumericByteFieldById(out, Gff4::FieldId::MMHEmitterFlipbookType, flipType);
    SetNumericByteFieldById(out, Gff4::FieldId::MMHFlipbookRows, rows);
    SetNumericByteFieldById(out, Gff4::FieldId::MMHFlipbookColumns, columns);
    SetByteFieldById(out, Gff4::FieldId::MMHFlipbookRandomStartFrame,
                     node->GetAttribute(L"RandomStartFrame", g_emptyString).WideToLong() != 0);
    out->SetStringField(Gff4::FieldId::MMHNodeEmitUserParamName, &node->GetAttribute(L"UserParamName", g_emptyString));
    SetByteFieldById(out, Gff4::FieldId::MMHUseVariationTint,
                     node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0);
}

// FUNCTION: 0x005A1960
void GraphicsStructures::XMLToGff4Converter::ReadXMLSplatParticle(XML_Document_Node *node, Gff4::FlatRef *out)
{
    float color[4];
    color[0] = 0.0f;
    color[1] = 0.0f;
    color[2] = 0.0f;
    color[3] = 0.0f;
    ParseVector4Text(GetAttr(node, L"AgeMapColorMultiplier", "1 1 1 1"), color);
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsWidth, GetAttr(node, L"Width", L"0").WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsHeight, GetAttr(node, L"Height", L"0").WideToFloat());
    SetDwordFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsNumsamplesWidth,
                      GetAttr(node, L"NumSamplesW", L"0").WideToLong());
    SetDwordFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsNumsamplesHeight,
                      GetAttr(node, L"NumSamplesH", L"0").WideToLong());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsOrientationRange,
                      GetAttr(node, L"OrientationRangeRadians", L"0").WideToFloat());
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsLife, GetAttr(node, L"Lifespan", L"0").WideToFloat());
    out->SetStringField(Gff4::FieldId::MMHNodeEmitSplatParamsMaterialName,
                        &node->GetAttribute(L"MaterialObject", g_emptyString));
    {
        Gff4::TemplateView t;
        out->SetDword4Field(
            out->GetTemplateView(&t)->FindFieldById(Gff4::FieldId::MMHNodeEmitSplatparamsAgemapColorMultiplier), color);
    }
    unsigned int flip = ParseFlipbookType(&node->GetAttribute(L"FlipbookType", g_emptyString));
    SetNumericByteFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookType, flip);
    int rows = node->GetAttribute(L"FlipbookRows", g_emptyString).WideToLong();
    int cols = node->GetAttribute(L"FlipbookColumns", g_emptyString).WideToLong();
    SetNumericByteFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookRows, rows);
    SetNumericByteFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookColumns, cols);
    SetFloatFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookFramesPerSecond,
                      node->GetAttribute(L"FramesPerSecond", g_emptyString).WideToFloat());
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookRandomStartFrame,
                     node->GetAttribute(L"RandomStartFrame", g_emptyString).WideToLong() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHNodeEmitSplatparamsHoldLastFrame,
                     node->GetAttribute(L"HoldLastFrame", g_emptyString).WideToLong() != 0);
}

// FUNCTION: 0x005A20C0
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeEmitterGroup(XML_Document_Node *node, Gff4::FlatRef *out)
{
    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialObject, &node->GetAttribute(L"MaterialObject", g_emptyString));
}

// FUNCTION: 0x005A2190
void GraphicsStructures::XMLToGff4Converter::ReadXMLEmitterAttachment(XML_Document_Node *node, Gff4::FlatRef *out)
{
    SetDwordFieldById(out, Gff4::FieldId::MMHEmitterEmitterAttachmentType,
                      ParseEmitterAttachmentType(&node->GetAttribute(L"Type", g_emptyString)));
    out->SetStringField(Gff4::FieldId::MMHEmitterEmitterAttachmentName, &node->GetAttribute(L"Name", g_emptyString));
    SetByteFieldById(out, Gff4::FieldId::MMHEmitterEmitterAttachmentSpawnOnSurface,
                     node->GetAttribute(L"SpawnOnSurface", g_emptyString).WideToLong() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHEmitterEmitterAttachmentUseNormalForVelocity,
                     node->GetAttribute(L"UseNormalForVelocity", g_emptyString).WideToLong() != 0);
}

// FUNCTION: 0x005A2360
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeTerrain(XML_Document_Node *node, Gff4::FlatRef *out)
{
    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHID, &node->GetAttribute(L"ID", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialObject, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialLibrary, &node->GetAttribute(L"MaterialLibrary", g_emptyString));
}

// FUNCTION: 0x005A24B0
void GraphicsStructures::XMLToGff4Converter::ReadXMLAttribute(XML_Document_Node *node, Gff4::FlatRef *out)
{
    {
        out->SetStringField(Gff4::FieldId::MMHAttributeName, (&node->GetAttribute(L"AttributeName", g_emptyString)));
    }
    {
        out->SetStringField(Gff4::FieldId::MMHAttributeSourceName, (&node->GetAttribute(L"SourceName", g_emptyString)));
    }
}

// FUNCTION: 0x005A2580
void GraphicsStructures::XMLToGff4Converter::ReadXMLExport(XML_Document_Node *node, Gff4::FlatRef *out)
{
    ECBase::ECString name = node->GetAttribute(L"ExportName", g_emptyString).ToLowerAscii();
    l0d4[name] = *out;
    out->SetStringField(Gff4::FieldId::MMHExportExportName, &name);
    SetDwordFieldById(out, Gff4::FieldId::MMHExportTagVariableType,
                      GetExportValueId(&node->GetAttribute(L"TagName", g_emptyString)));
    SetDwordFieldById(out, Gff4::FieldId::MMHExportControllerType,
                      ParseExportControllerType(&node->GetAttribute(L"ControllerType", g_emptyString)));
}

// FUNCTION: 0x005A2740
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeCrustHierarchy(XML_Document_Node *xmlNode,
                                                                       Gff4::FlatRef *flatRef)
{
    flatRef->SetStringField(Gff4::FieldId::MMHName, &xmlNode->GetAttribute(L"Name", g_emptyString));
    SetNumericByteFieldById(flatRef, Gff4::FieldId::MMHNodeCrustHookID,
                            xmlNode->GetAttribute(L"HookID", g_emptyString).WideToLong());
}

static inline void WriteClothFlag(XML_Document_Node *node, Gff4::FlatRef *out, unsigned int field,
                                  const ECBase::ECString &name)
{
    out->SetByteFieldById(field, node->GetAttribute(name, g_emptyString).WideToLong() != 0);
}

// FUNCTION: 0x005A2830
void GraphicsStructures::XMLToGff4Converter::ReadXMLNamedNode(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    flatRef->SetStringField(Gff4::FieldId::MMHName, &xmlNode->GetAttribute(L"Name", g_emptyString));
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
    unsigned int solverIterations = attr.empty() ? 5 : attr.WideToLong();

    attr = node->GetAttribute(L"WakeUpCounter", g_emptyString);
    float wakeUpCounter = attr.empty() ? NX_SLEEP_INTERVAL : attr.WideToFloat();

    attr = node->GetAttribute(L"SleepLinearVelocity", g_emptyString);
    float sleepLinearVelocity = attr.empty() ? -1.0f : attr.WideToFloat();

    Vector3f externalAcceleration;
    attr = node->GetAttribute(L"ExternalAcceleration", g_emptyString);
    if (!attr.empty())
    {
        this->ParseVector3Text(attr, &externalAcceleration.x);
    }

    out->SetStringField(Gff4::FieldId::MMHName, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHID, &node->GetAttribute(L"ID", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialObject, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(Gff4::FieldId::MMHMaterialLibrary, &node->GetAttribute(L"MaterialLibrary", g_emptyString));

    WriteClothFlag(node, out, Gff4::FieldId::MMHMeshCastRuntimeShadow, L"CastRuntimeShadow");

    SetFloatFieldById(out, Gff4::FieldId::MMHClothThickness, thickness);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothDensity, density);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothBendingStiffness, bendingStiffness);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothStretchingStiffness, stretchingStiffness);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothDampingCoefficient, dampingCoefficient);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothFriction, friction);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothPressure, pressure);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothTearFactor, tearFactor);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothCollisionResponseCoefficient, collisionResponse);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothAttachmentResponseCoefficient, attachmentResponse);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothAttachmentTearFactor, attachmentTearFactor);
    SetDwordFieldById(out, Gff4::FieldId::MMHClothSolverIterations, solverIterations);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHClothExternalAcceleration),
                         &externalAcceleration.x);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothWakeUpCounter, wakeUpCounter);
    SetFloatFieldById(out, Gff4::FieldId::MMHClothSleepLinearVelocity, sleepLinearVelocity);

    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagPressure, L"CF_PRESSURE");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagStatic, L"CF_STATIC");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagDisableCollision, L"CF_DISABLE_COLLISION");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagSelfcollision, L"CF_SELFCOLLISION");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagVisualization, L"CF_VISUALIZATION");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagGravity, L"CF_GRAVITY");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagBending, L"CF_BENDING");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagBendingOrtho, L"CF_BENDING_ORTHO");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagDamping, L"CF_DAMPING");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagCollisionTwoway, L"CF_COLLISION_TWOWAY");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagTriangleCollision, L"CF_TRIANGLE_COLLISION");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagTearable, L"CF_TEARABLE");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagHardware, L"CF_HARDWARE");
    WriteClothFlag(node, out, Gff4::FieldId::MMHClothFlagComdamping, L"CF_COMDAMPING");

    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskAll, L"TAG_COLLISIONMASK_ALL");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskNone, L"TAG_COLLISIONMASK_NONE");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskItems, L"TAG_COLLISIONMASK_ITEMS");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskCreatures, L"TAG_COLLISIONMASK_CREATURES");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskPlaceables, L"TAG_COLLISIONMASK_PLACEABLES");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskTriggers, L"TAG_COLLISIONMASK_TRIGGERS");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskStaticGeometry, L"TAG_COLLISIONMASK_STATICGEOMETRY");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskEffects, L"TAG_COLLISIONMASK_EFFECTS");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskWaypoints, L"TAG_COLLISIONMASK_WAYPOINTS");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskNonwalkable, L"TAG_COLLISIONMASK_NONWALKABLE");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskWalkable, L"TAG_COLLISIONMASK_WALKABLE");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskWater, L"TAG_COLLISIONMASK_WATER");
    WriteClothFlag(node, out, Gff4::FieldId::MMHShapeCollisionMaskTerrainWall, L"TAG_COLLISIONMASK_TERRAIN_WALL");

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
    out->SetOffsetField(out->GetTemplateView().FindFieldById(Gff4::FieldId::MMHClothCookedDataStream), offset);
    delete stream;
    clothPoints.clear();
    clothIndices.clear();
}

namespace GraphicsStructures
{
static inline void SetDwordValueById(Gff4::FlatRef *out, unsigned int id, unsigned int value)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), &value);
}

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
        stream->XMLNodeBuilder_data.buffer = &(*it)->name50[0];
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
        out->SetStringField(Gff4::FieldId::Name, &meshChunk->name);
    SetDwordFieldById(out, Gff4::FieldId::MeshChunkVertexSize, meshChunk->vertexSize);
    SetDwordValueById(out, Gff4::FieldId::MeshChunkVertexCount, meshChunk->vertexCount);
    SetDwordValueById(out, Gff4::FieldId::MeshChunkIndexCount, meshChunk->indexCount);
    SetDwordValueById(out, Gff4::FieldId::MeshChunkPrimitiveType, meshChunk->primitiveType);
    SetDwordValueById(out, Gff4::FieldId::MeshChunkIndexFormat, meshChunk->indexFormat);

    Gff4::FlatFile *file = out->file;
    unsigned int vertices = file->AppendByteArray(meshChunk->GetVertexDataSize(), meshChunk->vertexData);
    file = out->file;
    unsigned int indices = file->AppendByteArray(meshChunk->GetIndexDataSize(), meshChunk->indexData);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(Gff4::FieldId::MeshVertexData), vertices);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(Gff4::FieldId::MeshIndexData), indices);

    Gff4::Field *field = out->GetTemplateView().FindFieldById(Gff4::FieldId::MeshChunkBounds);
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
    StoreVector(bounds, Gff4::FieldId::MeshBoundsBoxMin, box.min, 1.0f);
    StoreVector(bounds, Gff4::FieldId::MeshBoundsBoxMax, box.max, 1.0f);
    StoreVector(bounds, Gff4::FieldId::MeshBoundsSphere, sphere.center, sphere.radius);

    VertexElement *elements = meshChunk->vertexElements;
    unsigned int count = CountVertexElements(elements);
    Gff4::FlatFile *vertexFile = out->file;
    unsigned int offset = vertexFile->AllocStructArray(tmplVertexDecl, count, 0);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(Gff4::FieldId::MeshChunkVertexDeclarator), offset);
    Gff4::FlatListRef list;
    out->file->GetOffsetFirstRefAt(&list, offset);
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
    SetDwordFieldById(out, Gff4::FieldId::MMHClothAttachmentType, typeValue);
    SetByteFieldById(out, Gff4::FieldId::MMHClothAttachmentFlagTwoWayAttachment,
                     node->GetAttribute(L"TwoWayAttachment", g_emptyString).WideToLong() != 0);
    SetByteFieldById(out, Gff4::FieldId::MMHClothAttachmentFlagTearableAttachment,
                     node->GetAttribute(L"TearableAttachment", g_emptyString).WideToLong() != 0);
    if (type == 2 || type == 3)
    {
        out->SetStringField(Gff4::FieldId::MMHClothAttachmentShapeName,
                            &node->GetAttribute(L"ShapeName", g_emptyString));
        if (type == 3)
        {
            Vector3f pos;
            ECBase::ECString localPos;
            localPos = node->GetAttribute(L"LocalPos", g_emptyString);
            if (!localPos.empty())
                ParseVector3Text(localPos, &pos.x);
            SetDwordFieldById(out, Gff4::FieldId::MMHClothAttachmentVertexID,
                              node->GetAttribute(L"VertexID", g_emptyString).WideToLong());
            SetVectorField(out, Gff4::FieldId::MMHClothAttachmentLocalPos, &pos.x);
        }
    }
}

// FUNCTION: 0x005A4AD0
void GraphicsStructures::XMLToGff4Converter::ReadXMLShape(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    Gff4::FlatFile *file = ref->file;
    unsigned type = ParseShapeType(&node->GetAttribute(L"Type", g_emptyString));
    Math::Vector4f rotation;
    Math::Vector4f position;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    rotation.w = 1.0f;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    position.w = 1.0f;
    ParseVector4Text(node->GetAttribute(L"Rotation", g_emptyString), &rotation.x);
    ParseVector4Text(node->GetAttribute(L"Position", g_emptyString), &position.x);
    unsigned group = ParseCollisionGroup(node->GetAttribute(L"CollisionGroup", g_emptyString));
    ECBase::ECString allow;
    allow = node->GetAttribute(L"AllowEmitterSpawn", g_emptyString);
    int enabled = allow.empty() ? 1 : allow.WideToLong();
    unsigned value = type;
    SetDwordFieldById(ref, Gff4::FieldId::MMHShapeType, value);
    ref->SetStringField(Gff4::FieldId::MMHShapeName, &node->GetAttribute(L"Name", g_emptyString));
    ref->SetStringField(Gff4::FieldId::MMHShapePmatName, &node->GetAttribute(L"PMatName", g_emptyString));
    ref->SetFloat4Field(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHShapeRotation), &rotation.x);
    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHShapePosition), position);
    {
        unsigned groupValue = group;
        SetDwordFieldById(ref, Gff4::FieldId::MMHCollisionGroup, groupValue);
    }
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskAll,
                     node->GetAttribute(L"GROUP_MASK_ALL", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskNone,
                     node->GetAttribute(L"GROUP_MASK_NONE", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskItems,
                     node->GetAttribute(L"GROUP_MASK_ITEMS", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskCreatures,
                     node->GetAttribute(L"GROUP_MASK_CREATURES", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskPlaceables,
                     node->GetAttribute(L"GROUP_MASK_PLACEABLES", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskTriggers,
                     node->GetAttribute(L"GROUP_MASK_TRIGGERS", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskStaticGeometry,
                     node->GetAttribute(L"GROUP_MASK_STATICGEOMETRY", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskEffects,
                     node->GetAttribute(L"GROUP_MASK_EFFECTS", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskWaypoints,
                     node->GetAttribute(L"GROUP_MASK_WAYPOINTS", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskNonwalkable,
                     node->GetAttribute(L"GROUP_MASK_NONWALKABLE", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskWalkable,
                     node->GetAttribute(L"GROUP_MASK_WALKABLE", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskWater,
                     node->GetAttribute(L"GROUP_MASK_WATER", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeCollisionMaskTerrainWall,
                     node->GetAttribute(L"GROUP_MASK_TERRAIN_WALL", g_emptyString).EqualsNoCase(L"true"));
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeAllowEmitterSpawn, enabled != 0);
    SetByteFieldById(ref, Gff4::FieldId::MMHShapeFadeable,
                     node->GetAttribute(L"Fadeable", g_emptyString).EqualsNoCase(L"true"));
    shapeVolume = 0.0f;
    switch (type)
    {
    case 2: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhyBox, 0));
        ref->SetStructRefFieldById(Gff4::FieldId::MMHShapeTypeStruct, &shape);
        ReadXMLShapeBox(node, &shape);
        break;
    }
    case 3: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhyCapsule, 0));
        ref->SetStructRefFieldById(Gff4::FieldId::MMHShapeTypeStruct, &shape);
        ReadXMLShapeCapsule(node, &shape);
        break;
    }
    case 1: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhySphere, 0));
        ref->SetStructRefFieldById(Gff4::FieldId::MMHShapeTypeStruct, &shape);
        ReadXMLShapeSphere(node, &shape);
        break;
    }
    case 5: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhyMesh, 0));
        ref->SetStructRefFieldById(Gff4::FieldId::MMHShapeTypeStruct, &shape);
        ReadPHYMeshShape(node, &shape);
        break;
    }
    case 4: {
        Gff4::FlatRef shape;
        file->GetRefAtOffset(&shape, file->AllocStruct(tmplPhyConvex, 0));
        ref->SetStructRefFieldById(Gff4::FieldId::MMHShapeTypeStruct, &shape);
        StorePHYMeshShapeCookedData(node, &shape);
        break;
    }
    }
    SetFloatFieldById(ref, Gff4::FieldId::MMHShapeVolume, shapeVolume);
}

static inline void SetJointType(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    // VC8 emits a direct call through this member pointer and keeps the joint type in the input record.
    void (Gff4::FlatRef::*setter)(Gff4::Field *, const unsigned int *) const = &Gff4::FlatRef::SetDwordField;
    (out->*setter)(out->GetTemplateView().FindFieldById(id), v);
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
    ref->SetStringField(Gff4::FieldId::MMHJointTarget, &node->GetAttribute(L"Target", g_emptyString));
    {
        values.value = values.type;
        SetJointType(ref, Gff4::FieldId::MMHJointType, &values.value);
        SetVectorField(ref, Gff4::FieldId::MMHJointLocalNormal1, &vectors.normal1.x);
        SetVectorField(ref, Gff4::FieldId::MMHJointLocalNormal2, &vectors.normal2.x);
        SetVectorField(ref, Gff4::FieldId::MMHJointLocalAnchor1, &vectors.anchor1.x);
        SetVectorField(ref, Gff4::FieldId::MMHJointLocalAnchor2, &vectors.anchor2.x);
        SetVectorField(ref, Gff4::FieldId::MMHJointLocalAxis1, &vectors.axis1.x);
        SetVectorField(ref, Gff4::FieldId::MMHJointLocalAxis2, &vectors.axis2.x);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointMaxForce, values.force);
        SetFloatFieldById(ref, Gff4::FieldId::MMHJointMaxTorque, values.torque);
    }
    SetByteFieldById(ref, Gff4::FieldId::MMHJointCollisionEnabled,
                     node->GetAttribute(L"CollisionEnabled", g_emptyString).WideToLong() != 0);
    {
        Gff4::FlatFile *file = ref->file;
        Gff4::FlatRef child;
        switch (values.type)
        {
        case 0: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyCylinder, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            break;
        }
        case 1: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyJointD6, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            ReadXMLJointD6(values.node, &child);
            break;
        }
        case 2: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyDistance, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            ReadXMLJointDistance(values.node, &child);
            break;
        }
        case 3: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyFixed, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            break;
        }
        case 4: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyPrismatic, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            break;
        }
        case 5: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhy328, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            break;
        }
        case 6: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyPrismaticSpring, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            break;
        }
        case 7: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyPulley, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            ReadXMLJointPulley(values.node, &child);
            break;
        }
        case 8: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhyRevolute, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            ReadXMLJointRevolute(values.node, &child);
            break;
        }
        case 9: {
            file->GetRefAtOffset(&child, file->AllocStruct(tmplPhySpherical, 0));
            ref->SetStructRefFieldById(Gff4::FieldId::MMHJointTypeStruct, &child);
            ReadXMLJointSpherical(values.node, &child);
            break;
        }
        }
    }
}

// FUNCTION: 0x005A60D0
GraphicsStructures::XMLToGff4Converter::XMLToGff4Converter(const char *xml, int size)
    : root(0), f9c(false), f9d(false), unkA0(0), fA4(false), v0a8(0), meshChunk(0), shapeVolume(0.0f), nodeStack(0),
      boneIndexCount(0), l0d4(NullRef()), f108(0x20484d4d, 0x312e3056), f1b4(0x20594850, 0x312e3056)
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

static inline bool HasChildDescendant(const std::vector<XML_Document_Node *>::const_iterator &child,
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
            if (name.EqualsNoCase(L"Data") && GetCurrentNodeType() == XMLNodeType_MeshGroup)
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
            ref->SetOffsetField(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHChildren), blockOffset);
            Gff4::FlatBlockRef list = file->GetBlockRef(blockOffset);
            // The count is followed by (type word, byte offset) entries.
            for (unsigned i = 0; i < offsets.size(); ++i)
            {
                const unsigned long &childOffset = offsets[i];
                Gff4::FlatBlockRef entry(list.file,
                                         list.offset + sizeof(unsigned) + i * sizeof(Gff4::GenericListEntry));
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
            ref->SetOffsetField(ref->GetTemplateView().FindFieldById(Gff4::FieldId::MMHChildren), block);
            Gff4::FlatBlockRef list = file->GetBlockRef(block);
            // The count is followed by (type word, byte offset) entries.
            for (unsigned i = 0; i < offsets.size(); ++i)
            {
                const unsigned long &childOffset = offsets[i];
                Gff4::FlatBlockRef entry(list.file,
                                         list.offset + sizeof(unsigned) + i * sizeof(Gff4::GenericListEntry));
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
void GraphicsStructures::XMLToGff4Converter::ReadXMLModelNodes(XML_Document_Node **xmlNode, Gff4::FlatRef *ref)
{
    ReadXMLModelNodes(*xmlNode, ref);
}

// FUNCTION: 0x005A78F0
unsigned char GraphicsStructures::XMLToGff4Converter::ReadXMLPhysicsNodes(XML_Document_Node **xmlNode,
                                                                          Gff4::FlatRef *ref)
{
    XML_Document_Node *node = *xmlNode;
    return ReadXMLPhysicsNodes(node, ref);
}

// FUNCTION: 0x005A7900
void GraphicsStructures::XMLToGff4Converter::DefineMMHTemplates(XML_Document_Node **xmlNode, Gff4::FlatFile *flatFile)
{
    {
        Gff4::Template t(0x61746164); // 'data'
        t.AddField(Gff4::FieldId::MMHDataSemantic, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHDataIsIndexStream, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHDataType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHDataLooping, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHDataInstanced, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHDataCount, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHDataPrimitiveType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHDataFrequency, Gff4::kFieldTypeUint32);
        AddField(t, Gff4::FieldId::Vector3fList, 0x8000000a);
        AddField(t, Gff4::FieldId::Uint16List, 0x80000002);
        tmplData = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c727477); // 'wtrl'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialObject, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHWeapontrailSegmentLength, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHWeapontrailDuration, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHUseVariationTint, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplWeaponTrail = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x786f6262); // 'bbox'
        t.AddField(Gff4::FieldId::MMHBoundingBoxMin, Gff4::kFieldTypeVector4f);
        t.AddField(Gff4::FieldId::MMHBoundingBoxMax, Gff4::kFieldTypeVector4f);
        tmplBoundingBox = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73646e62); // 'bnds'
        AddField(t, Gff4::FieldId::MeshBoundsBoxMin, Gff4::kFieldTypeVector4f);
        AddField(t, Gff4::FieldId::MeshBoundsBoxMax, Gff4::kFieldTypeVector4f);
        AddField(t, Gff4::FieldId::MeshBoundsSphere, Gff4::kFieldTypeVector4f);
        tmplBounds = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74727078); // 'xprt'
        t.AddField(Gff4::FieldId::MMHExportTagVariableType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHExportExportName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHExportControllerType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHExportControllerIndex, Gff4::kFieldTypeUint32);
        tmplExport = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x72747461); // 'attr'
        t.AddField(Gff4::FieldId::MMHAttributeName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHAttributeSourceName, Gff4::kFieldTypeString);
        tmplAttribute = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x61746f72); // 'rota'
        t.AddField(Gff4::FieldId::MMHRotation, Gff4::kFieldTypeQuaternionf);
        tmplRotation = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c737274); // 'trsl'
        t.AddField(Gff4::FieldId::MMHTranslation, Gff4::kFieldTypeVector4f);
        tmplTranslation = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c616373); // 'scal'
        t.AddField(Gff4::FieldId::MMHScale, Gff4::kFieldTypeFloat32);
        tmplScale = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x20747461); // 'att '
        t.AddField(Gff4::FieldId::MMHClothAttachmentType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHClothAttachmentFlagTwoWayAttachment, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothAttachmentFlagTearableAttachment, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothAttachmentShapeName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHClothAttachmentVertexID, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHClothAttachmentLocalPos, Gff4::kFieldTypeVector3f);
        tmplClothAttachment = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c746163); // 'catl'
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplClothAttachmentList = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c647476); // 'vtdl'
        t.AddField(Gff4::FieldId::MeshVertexDeclaratorStream, Gff4::kFieldTypeSint32);
        t.AddField(Gff4::FieldId::MeshVertexDeclaratorOffset, Gff4::kFieldTypeSint32);
        t.AddField(Gff4::FieldId::MeshVertexDeclaratorDatatype, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MeshVertexDeclaratorUsage, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MeshVertexDeclaratorUsageIndex, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MeshVertexDeclaratorMethod, Gff4::kFieldTypeUint32);
        tmplVertexDecl = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7267736d); // 'msgr'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MeshChunkVertexSize, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MeshChunkVertexCount, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MeshChunkIndexCount, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MeshChunkPrimitiveType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MeshChunkIndexFormat, Gff4::kFieldTypeUint32);
        AddField(t, Gff4::FieldId::MeshVertexData, 0x80000000);
        AddField(t, Gff4::FieldId::MeshIndexData, 0x80000000);
        AddField(t, Gff4::FieldId::MeshChunkBounds, tmplBounds | 0x40000000);
        AddField(t, Gff4::FieldId::MeshChunkVertexDeclarator, tmplVertexDecl | 0xc0000000);
        tmplMeshGroup = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c636e); // 'nclt'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHID, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialObject, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialLibrary, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMeshCastRuntimeShadow, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothThickness, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothDensity, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothBendingStiffness, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothStretchingStiffness, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothDampingCoefficient, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothFriction, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothPressure, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothTearFactor, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothCollisionResponseCoefficient, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothAttachmentResponseCoefficient, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothAttachmentTearFactor, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothSolverIterations, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHClothExternalAcceleration, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHClothWakeUpCounter, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothSleepLinearVelocity, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHClothFlagPressure, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagStatic, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagDisableCollision, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagSelfcollision, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagVisualization, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagGravity, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagBending, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagBendingOrtho, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagDamping, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagCollisionTwoway, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagTriangleCollision, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagTearable, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagHardware, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHClothFlagComdamping, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskAll, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskNone, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskItems, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskCreatures, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskPlaceables, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskTriggers, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskStaticGeometry, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskEffects, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskWaypoints, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskNonwalkable, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskWalkable, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskWater, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskTerrainWall, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHClothCookedDataStream, 0x80000000);
        AddField(t, Gff4::FieldId::MMHClothMeshGroupStruct, tmplMeshGroup | 0x40000000);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplCloth = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74737263); // 'crst'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeCrustHookID, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplCrust = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6e72746e); // 'ntrn'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHID, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialObject, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialLibrary, Gff4::kFieldTypeString);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplTerrain = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74616d65); // 'emat'
        t.AddField(Gff4::FieldId::MMHEmitterEmitterAttachmentType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHEmitterEmitterAttachmentName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHEmitterEmitterAttachmentSpawnOnSurface, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHEmitterEmitterAttachmentUseNormalForVelocity, Gff4::kFieldTypeUint8);
        tmplEmitterAttachment = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73616d65); // 'emas'
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplEmitterAttachmentList = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x766e7073); // 'spnv'
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeOptionsSpawnWithinVolume, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeOptionsInvertSpawnVolumeNorms, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeOptionsNormalsAsDirection, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeType, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeRadius, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeCylinderLength, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeCylinderAxis, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeBoxMin, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHNodeSpawnVolumeBoxMax, Gff4::kFieldTypeVector3f);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplSpawnVolume = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c656d61); // 'amel'
        t.AddField(Gff4::FieldId::MMHNodeAgeMapElementPercentLifeElapsed, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeAgeMapElementScaleX, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeAgeMapElementScaleY, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeAgeMapElementColor, Gff4::kFieldTypeColor4f);
        tmplAgeMapElement = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616d61); // 'amap'
        t.AddField(Gff4::FieldId::MMHNodeAgeMapCount, Gff4::kFieldTypeUint32);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplAgeMap = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746d656e); // 'nemt'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialObject, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialLibrary, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeEmitBirthRate, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitBirthRateRange, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitLife, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitLifeRange, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitScaleRange, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitInitialSpeed, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitInitialSpeedRange, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitAcceleration, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitInitialRotation, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitInitialRotationRange, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitInitialRotationSpeed, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitInitialRotationSpeedRange, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitRotationalAcceleration, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeInvEmitterMovementSpreadUpdateDelay, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSpawnSpreadX, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSpawnSpreadY, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitMovementSpreadX, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitMovementSpreadY, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHEmitterTargetName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHEmitterTargetAttraction, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHEmitterTargetRadius, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitOrientationBehavior, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHNodeEmitParticleInheritance, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHNodeEmitType, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsBirthrateInParticlesPerMeter, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsParticlesAffectedByWind, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitGravityMultiplier, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsParticlesFollowPath, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsLinkParticlesTogether, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsUpdateOnlyWhenVisible, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsEnableParticleCollisions, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsInheritVelocityInsteadOfPos, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHEmitterSpawnDirectionTracksTarget, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHEmitterKillParticleWhenTargetHit, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHEmitterIsPhysicsEmitter, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHEmitterIsPhysicsObjectSpawnEmitter, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitAgemapColorMultiplier, Gff4::kFieldTypeColor4f);
        t.AddField(Gff4::FieldId::MMHNodeEmitAgemapScalexMultiplier, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitAgemapScaleyMultiplier, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitMeshParticleModelName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsBounciness, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsFriction, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitWorldAxisAcceleration, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MmnNodeEmitVertexFormat, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitOptionsObjectSpaceAcceleration, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitUvDistributionSize, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHNodeEmitCanParticlesSplat, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitMeshParticleUpAxis, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHNodeEmitMeshParticleRollAxis, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHFlipbookFramesPerSecond, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHEmitterFlipbookType, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHFlipbookRows, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHFlipbookColumns, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHFlipbookRandomStartFrame, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitIgnoreDistortion, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitUserParamName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeEmitLod, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHUseVariationTint, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplEmitter = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x616c7073); // 'spla'
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsWidth, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsHeight, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsNumsamplesWidth, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsNumsamplesHeight, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsOrientationRange, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsLife, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookType, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookFramesPerSecond, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookRows, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookColumns, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookRandomStartFrame, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatParamsMaterialName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatparamsHoldLastFrame, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeEmitSplatparamsAgemapColorMultiplier, Gff4::kFieldTypeColor4f);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplSplat = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x676d656e); // 'nemg'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialObject, Gff4::kFieldTypeString);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplEmitterGroup = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x72706c6e); // 'nlpr'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplLightProbe = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c66726e); // 'nrfl'
        t.AddField(Gff4::FieldId::EnvLightProbeEnvMap, Gff4::kFieldTypeString);
        tmplReflection = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7272696e); // 'nirr'
        t.AddField(Gff4::FieldId::MMHLightprobeIrradianceRes, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHLightProbeIrradianceRed, Gff4::kFieldTypeMatrix4x4f);
        t.AddField(Gff4::FieldId::MMHLightProbeIrradianceGreen, Gff4::kFieldTypeMatrix4x4f);
        t.AddField(Gff4::FieldId::MMHLightProbeIrradianceBlue, Gff4::kFieldTypeMatrix4x4f);
        tmplIrradiance = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c616e); // 'nalt'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeAmbientLightColor, Gff4::kFieldTypeColor4f);
        t.AddField(Gff4::FieldId::MMHUseVariationTint, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplAmbientLight = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c706e); // 'nplt'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHID, Gff4::kFieldTypeSint32);
        t.AddField(Gff4::FieldId::MMHNodePointLightColor, Gff4::kFieldTypeColor4f);
        t.AddField(Gff4::FieldId::MMHNodePointLightRadius, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodePointLightIntensityVariation, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodePointLightIntensityPeriod, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodePointLightIntensityPeriodDelta, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodePointLightIsStatic, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeLightAffectDomain, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHLightCanBeOccluded, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHNodeLightVersion, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHUseVariationTint, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplPointLight = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70727375); // 'usrp'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplUserProp = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616e73); // 'snap'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplSnap = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x67746d65); // 'emtg'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplEmitterTarget = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x65646f6e); // 'node'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeSoundMaterial, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHBoneIndex, Gff4::kFieldTypeSint32);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplNode = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6868736d); // 'mshh'
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeMeshName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMeshGroupName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHID, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialObject, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMaterialLibrary, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHMeshCastRuntimeShadow, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHMeshCastBakedShadow, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHMeshReceiveRuntimeShadow, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHMeshReceiveBakedShadow, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHMeshCutAway, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHMeshPunchThrough, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHMeshIsVFXMesh, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHMeshMaterialColor, Gff4::kFieldTypeColor4f);
        AddField(t, Gff4::FieldId::MMHMeshBonesUsed, 0x80000004);
        t.AddField(Gff4::FieldId::MMHUseVariationTint, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        t.AddField(Gff4::FieldId::MMHMeshDefaultHidden, Gff4::kFieldTypeUint8);
        tmplMesh = flatFile->AddAlignedTemplate(&t);
    }

    Gff4::Template root(0x686c646d); // 'mdlh'
    root.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
    root.AddField(Gff4::FieldId::MMHModelHierarchyModelDataName, Gff4::kFieldTypeString);
    root.AddField(Gff4::FieldId::MMHFacialAnimationBlueprintName, Gff4::kFieldTypeString);
    root.AddField(Gff4::FieldId::MMHTotalBones, Gff4::kFieldTypeUint32);
    root.AddField(Gff4::FieldId::MMHTotalExports, Gff4::kFieldTypeUint32);
    AddField(root, Gff4::FieldId::MMHModelMeshNameList, 0x8000000e);

    if (GetAttr(*xmlNode, L"UseRemoteMaterial", L"0").WideToLong() != 0)
    {
        root.AddField(Gff4::FieldId::MMHRemoteMaterialTint, Gff4::kFieldTypeVector4f);
        root.AddField(Gff4::FieldId::MMHRemoteMaterialDecalName, Gff4::kFieldTypeString);
        root.AddField(Gff4::FieldId::MMHRemoteMaterialFresnelFalloff, Gff4::kFieldTypeFloat32);
        root.AddField(Gff4::FieldId::MMHRemoteMaterialInvertFresnel, Gff4::kFieldTypeUint8);
        root.AddField(Gff4::FieldId::MMHRemoteMaterialAlpha, Gff4::kFieldTypeFloat32);
    }
    if (GetAttr(*xmlNode, L"PreSimulateTime", g_emptyString).size() != 0)
    {
        root.AddField(Gff4::FieldId::MMHEmitterPresimulateTime, Gff4::kFieldTypeFloat32);
    }
    AddField(root, Gff4::FieldId::MMHChildren, 0xa000ffff);
    flatFile->SetRootTemplate(&root);
}

// FUNCTION: 0x005AA420
void GraphicsStructures::XMLToGff4Converter::DefinePHYTemplates(Gff4::FlatFile *flatFile)
{
    {
        Gff4::Template t(0x6a687073);
        t.AddField(Gff4::FieldId::MMHJointSphericalSwingAxis, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointSphericalProjectionDistance, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointSphericalTwistLimitLow, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointSphericalTwistLimitHigh, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointSphericalSwingLimit, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointSphericalTwistSwing, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointSphericalSwingSpring, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointSphericalJointSpring, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointSphericalProjectionMode, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJointSphericalSphereFlags, Gff4::kFieldTypeUint32);
        tmplPhySpherical = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a766572);
        t.AddField(Gff4::FieldId::MMHJointRevoluteLimitLow, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointRevoluteLimitHigh, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointRevoluteProjectionDistance, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointRevoluteProjectionAngle, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointRevoluteProjectionMode, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJointRevoluteSpring, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointRevoluteMotorVelTarget, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointRevoluteMotorMaxForce, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointRevoluteMotorFreeSpin, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHJointRevoluteRevoluteFlags, Gff4::kFieldTypeUint32);
        tmplPhyRevolute = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a796c70);
        t.AddField(Gff4::FieldId::MMHJointPulleyPulley1, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointPulleyPulley2, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointPulleyDistance, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointPulleyStiffness, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointPulleyRatio, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointPulleyMotorVelTarget, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointPulleyMotorMaxForce, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointPulleyMotorFreeSpin, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHJointPulleyPulleyFlags, Gff4::kFieldTypeUint32);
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
        t.AddField(Gff4::FieldId::MMHJointDistanceMinDistance, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointDistanceMaxDistance, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointDistanceSpring, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointDistanceDistanceFlags, Gff4::kFieldTypeUint32);
        tmplPhyDistance = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x206a3664);
        t.AddField(Gff4::FieldId::MMHJoint6dofXMotion, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofYMotion, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofZMotion, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofSwing1Motion, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofSwing2Motion, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofTwistMotion, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofLinearLimit, Gff4::kFieldTypeVector4f);
        t.AddField(Gff4::FieldId::MMHJoint6dofSwing1Limit, Gff4::kFieldTypeVector4f);
        t.AddField(Gff4::FieldId::MMHJoint6dofSwing2Limit, Gff4::kFieldTypeVector4f);
        t.AddField(Gff4::FieldId::MMHJoint6dofTwistLimitLow, Gff4::kFieldTypeVector4f);
        t.AddField(Gff4::FieldId::MMHJoint6dofTwistLimitHigh, Gff4::kFieldTypeVector4f);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveOrientation, Gff4::kFieldTypeQuaternionf);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveXDriveType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveXDriveSpring, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveXDriveDamping, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveXDriveForceLimit, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveYDriveSpring, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveXDriveSpring, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveYDriveDamping, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveYDriveForceLimit, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveZDriveType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveZDriveSpring, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveZDriveDamping, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveZDriveForceLimit, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveSwingDriveType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveSwingDriveSpring, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveSwingDriveDamping, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveSwingDriveForceLimit, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveTwistDriveType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveTwistDriveSpring, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveTwistDriveDamping, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveTwistDriveForceLimit, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveSlerpDriveType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveSlerpDriveSpring, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveSlerpDriveDamping, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveSlerpDriveForceLimit, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofDrivePosition, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveLinearVelocity, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJoint6dofDriveAngularVelocity, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJoint6dofProjectionDistance, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofProjectionAngle, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofGearRatio, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJoint6dofProjectionMode, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJoint6dofD6Flags, Gff4::kFieldTypeUint32);
        tmplPhyJointD6 = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a6c7963);
        tmplPhyCylinder = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x20746e6a);
        t.AddField(Gff4::FieldId::MMHJointTarget, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHJointType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHJointLocalNormal1, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointLocalNormal2, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointLocalAnchor1, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointLocalAnchor2, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointLocalAxis1, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointLocalAxis2, Gff4::kFieldTypeVector3f);
        t.AddField(Gff4::FieldId::MMHJointMaxForce, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointMaxTorque, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHJointCollisionEnabled, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHJointTypeStruct, 0x2000ffff);
        tmplPhyJoint = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73787663);
        AddField(t, Gff4::FieldId::MMHShapeCookedDataStream, 0x80000000);
        tmplPhyConvex = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7368736d);
        t.AddField(Gff4::FieldId::MMHShapeMeshShapeFlags, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHShapeMeshHeightFieldAxis, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHShapeMeshHeightFieldExtent, Gff4::kFieldTypeFloat32);
        AddField(t, Gff4::FieldId::MMHShapeCookedDataStream, 0x80000000);
        tmplPhyMesh = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73687073);
        t.AddField(Gff4::FieldId::MMHShapeRadius, Gff4::kFieldTypeFloat32);
        tmplPhySphere = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73706163);
        t.AddField(Gff4::FieldId::MMHShapeRadius, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHShapeHeight, Gff4::kFieldTypeFloat32);
        tmplPhyCapsule = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73786f62);
        t.AddField(Gff4::FieldId::MMHShapeBoxDim, Gff4::kFieldTypeVector3f);
        tmplPhyBox = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616873);
        t.AddField(Gff4::FieldId::MMHShapeType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHShapeName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHShapePmatName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHShapeRotation, Gff4::kFieldTypeQuaternionf);
        t.AddField(Gff4::FieldId::MMHShapePosition, Gff4::kFieldTypeVector4f);
        t.AddField(Gff4::FieldId::MMHCollisionGroup, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHShapeVolume, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskAll, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskNone, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskItems, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskCreatures, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskPlaceables, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskTriggers, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskStaticGeometry, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskEffects, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskWaypoints, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskNonwalkable, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskWalkable, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskWater, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeCollisionMaskTerrainWall, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeAllowEmitterSpawn, Gff4::kFieldTypeUint8);
        t.AddField(Gff4::FieldId::MMHShapeFadeable, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHShapeTypeStruct, 0x2000ffff);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplPhyShape = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a626f63);
        t.AddField(Gff4::FieldId::MMHNodeCollisionObjDensity, Gff4::kFieldTypeFloat32);
        t.AddField(Gff4::FieldId::MMHNodeCollisionObjType, Gff4::kFieldTypeUint32);
        t.AddField(Gff4::FieldId::MMHCollisionGroup, Gff4::kFieldTypeUint32);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplPhyCollisionObject = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x65646f6e);
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        t.AddField(Gff4::FieldId::MMHNodeSoundMaterial, Gff4::kFieldTypeUint8);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplNode = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6868736d);
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
        tmplMesh = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x686c646d);
        t.AddField(Gff4::FieldId::MMHName, Gff4::kFieldTypeString);
        AddField(t, Gff4::FieldId::MMHChildren, 0xa000ffff);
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
