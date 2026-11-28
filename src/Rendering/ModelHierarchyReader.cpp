#include "GraphicsStructures/ModelHierarchyReader.h"
#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Math/VectorUA4f.h"
#include <windows.h>
#include <string.h>
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Resources.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Gff4/TemplateView.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListPtr.h"
#include <intrin.h>
#include "Math/Vector3.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include <new>
#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterGroupBlueprint.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"
#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/ObjectNodeBone.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "ECBase/ECString.h"
// ReadWStringById exposes the hidden ECString result pointer in the shared
// header.
typedef ECBase::ECString (Gff4::StructReader::*StringValueReader)(unsigned int, const ECBase::ECString &);
template <> ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();
template <> void std::vector<unsigned int>::push_back(const unsigned int &val);
extern int DAT_00AF046C;

// FUNCTION: 0x00576060
GraphicsStructures::ModelHierarchyReader::~ModelHierarchyReader()
{
}

// FUNCTION: 0x0057A510
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::ModelHierarchyReader::
    GetBlueprint()
{
    return blueprint;
}

// FUNCTION: 0x0058C1A0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNodeAndFinish(void *node)
{
    VisitNodeChildren(static_cast<ObjectNodeBlueprint *>(node));
    static_cast<ObjectNodeEmitterBlueprint *>(node)->FinishLoading();
    return true;
}

// FUNCTION: 0x0058C1C0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNode(ObjectNodeBlueprint *node)
{
    VisitNodeChildren(node);
    return true;
}

extern "C" void _ReadWriteBarrier(void);

namespace GraphicsStructures
{

__forceinline void CopyRows(float *d, const void *s)
{
    __m128 *o = (__m128 *)d;
    const __m128 *p = (const __m128 *)s;
    o[0] = p[0];
    o[1] = p[1];
    o[2] = p[2];
    o[3] = p[3];
}

// FUNCTION: 0x0058C320
void *__cdecl ReadMatrix4x4(float *__restrict dst, const void *base, int offset)
{
    if (offset != -1)
    {
        Math::Matrix4x4f tmp;
        _ReadWriteBarrier();
        memcpy((void *)&tmp, (const char *)base + offset, 64);
        *(__m128 *)(dst + 0) = *(__m128 *)(tmp.m + 0);
        *(__m128 *)(dst + 4) = *(__m128 *)(tmp.m + 4);
        *(__m128 *)(dst + 8) = *(__m128 *)(tmp.m + 8);
        *(__m128 *)(dst + 12) = *(__m128 *)(tmp.m + 12);
        return dst;
    }
    CopyRows(dst, Math::Matrix4x4f::GetIdentity());
    return dst;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0058C940
bool GraphicsStructures::ModelHierarchyReader::VisitLightProbeNode(ObjectNodeLightProbeBlueprint *probeNode)
{
    VisitNodeChildren(probeNode);
    if (probeNode->envMapName.length() != 0)
        probeNode->LoadEnvMap(probeNode->envMapName);
    return true;
}

// FUNCTION: 0x0058CB40
bool GraphicsStructures::ModelHierarchyReader::ReadNodeTranslation(Gff4::StructReader *reader,
                                                                   ObjectNodeBlueprint *node)
{
    Math::Vector4f buf;
    Math::Vector4f out;
    Math::Vector4f def;
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    Gff4::StructReader *r = reader;
    r->ReadFloatVector4(&out, ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(0x179f), &def);
    def.x = out.x;
    def.y = out.y;
    def.z = out.z;
    def.w = out.w;
    def.NormalizeW();
    node->translation.v = def.v;
    return true;
}

// FUNCTION: 0x0058CF60
bool GraphicsStructures::ModelHierarchyReader::ReadNodeRotation(Gff4::StructReader *reader, ObjectNodeBlueprint *node)
{
    Math::Float4 tmp;
    Math::Float4 buf;
    Math::VectorUA4f *def = &reinterpret_cast<Math::VectorUA4f *>(&tmp)->Math::VectorUA4f::VectorUA4f(true);
    float *p = static_cast<float *>(reader->ReadFloatVector4ById(&buf, 0x17a0, def));
    node->rotation.x = p[0];
    node->rotation.y = p[1];
    node->rotation.z = p[2];
    node->rotation.w = p[3];
    return true;
}

namespace GraphicsStructures
{
bool __stdcall ReadNodeScale(Gff4::StructReader *reader, ObjectNodeBlueprint *node);
}
// FUNCTION: 0x0058CFB0
bool __stdcall GraphicsStructures::ReadNodeScale(Gff4::StructReader *reader, ObjectNodeBlueprint *node)
{
    Gff4::StructReader *r = reader;
    float def = 1.0f;
    Math::Vector4f s;
    void *field = r->GetTemplateView(&s.x)->FindFieldById(0x1886);
    float f = r->ReadFloat(field, &def);
    s.x = f;
    s.y = f;
    s.z = f;
    node->scale.v = s.v;
    return true;
}

// FUNCTION: 0x0058E2B0
namespace GraphicsStructures
{
void __fastcall AssignUIntVectorFromArray(std::vector<unsigned int> *vec, void *, unsigned int *array,
                                          unsigned int count)
{
    if (array != 0)
    {
        vec->assign(array, array + count);
    }
}
} // namespace GraphicsStructures

// FUNCTION: 0x0058E5D0
bool GraphicsStructures::ModelHierarchyReader::ReadLightProbeEnvMapNode(Gff4::StructReader *structReader,
                                                                        ObjectNodeLightProbeBlueprint *blueprint)
{
    fieldIds.push_back(7);
    blueprint->envMapName = (structReader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        0xc20, ECBase::ECString());
    fieldIds.pop_back();
    return true;
}

// FUNCTION: 0x00590C80
GraphicsStructures::ModelHierarchyReader::ModelHierarchyReader(unsigned int arg) : unk20(arg)
{
}

// FUNCTION: 0x00596820
bool GraphicsStructures::ModelHierarchyReader::FinishOwnBlueprint()
{
    return FinishBlueprint(&blueprint);
}

// FUNCTION: 0x00596830
bool GraphicsStructures::ModelHierarchyReader::ReadGff4(const void *image, unsigned int size)
{
    Gff4::ImageView view(const_cast<void *>(image), size);
    if (!view.IsValid())
    {
        return false;
    }

    Gff4::StructReader reader = view.GetRootStructReader();
    blueprint = ReadObjectBlueprint(&reader);
    if (!blueprint.IsValid())
    {
        return false;
    }
    return FinishOwnBlueprint();
}

// FUNCTION: 0x005968B0
bool GraphicsStructures::ModelHierarchyReader::LoadModelHierarchy(void *id)
{
    bool result = false;
    Resources resource = Resources::Find(id, DAT_00AF046C);
    if (resource.resource != 0)
        result = ReadGff4(resource.Data(), resource.Size());
    return result;
}

#pragma intrinsic(_ReadBarrier)

// ReadWStringById exposes the hidden ECString result pointer in the shared header.
template <>
void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::push_back(
    const Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &val);
// out of line in the exe (0x0087B6B0 size, 0x0058E370 resize, 0x0058D1E0 back)
template <> unsigned int std::vector<GraphicsStructures::ModelExport>::size() const;
template <> void std::vector<GraphicsStructures::ModelExport>::resize(unsigned int count);
template <> GraphicsStructures::ModelExport &ECBase::ECDynArray<GraphicsStructures::ModelExport>::Back();
// out of line in the exe (0x0058E340)
template <> void std::vector<GraphicsStructures::AgeMapKey>::resize(unsigned int count);

// FUNCTION: 0x0058C850
bool GraphicsStructures::ModelHierarchyReader::VisitMeshNode(void *meshNode)
{
    ObjectNodeMeshBlueprint *node = static_cast<ObjectNodeMeshBlueprint *>(meshNode);
    VisitNodeChildren(node);
    if (node->name2.length() > 0)
    {
        unsigned int count = blueprint.Get()->meshes.InlineSize();
        unsigned int index = node->meshIndex;
        if (!(count > index && blueprint.Get()->meshes[index].IsValid()))
            return false;
    }
    if (node->name2.length() > 0)
    {
        Mesh *mesh = blueprint.Get()->meshes[node->meshIndex].Get();
        MeshChunk *chunk = mesh->FindChunk(&node->name2);
        node->boundingShape = chunk;
        if (chunk == 0)
            return false;
        node->vertexCount = chunk->vertexCount;
    }
    return true;
}

// FUNCTION: 0x0058E6B0
bool GraphicsStructures::ModelHierarchyReader::ReadLightProbeIrradianceNode(Gff4::StructReader *structReader,
                                                                            ObjectNodeLightProbeBlueprint *blueprint)
{
    unsigned int six = 6;
    Gff4::TemplateView tv;
    Math::Matrix4x4f m;
    Math::Matrix4x4f d;
    ECBase::ECDynArray<unsigned int> *v = &fieldIds;
    v->push_back(six);
    if (structReader->GetTemplateView(&tv)->FindFieldById(0x18c0) != 0)
    {
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c0), &d);
        blueprint->irradianceRed.row[0] = m.row[0];
        blueprint->irradianceRed.row[1] = m.row[1];
        blueprint->irradianceRed.row[2] = m.row[2];
        blueprint->irradianceRed.row[3] = m.row[3];
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c1), &d);
        blueprint->irradianceGreen.row[0] = m.row[0];
        blueprint->irradianceGreen.row[1] = m.row[1];
        blueprint->irradianceGreen.row[2] = m.row[2];
        blueprint->irradianceGreen.row[3] = m.row[3];
        structReader->ReadMatrix4(&m, structReader->GetTemplateView(&tv)->FindFieldById(0x18c2), &d);
        blueprint->irradianceBlue.row[0] = m.row[0];
        blueprint->irradianceBlue.row[1] = m.row[1];
        blueprint->irradianceBlue.row[2] = m.row[2];
        blueprint->irradianceBlue.row[3] = m.row[3];
    }
    else
    {
        ECBase::ECString path = structReader->ReadWStringById(0x186d, ECBase::ECString());
        blueprint->LoadIrradianceFile(path);
    }
    if (v->InlineSize() != 0)
        v->RawLastRef() = v->RawLast() - 1;
    return true;
}

typedef unsigned int (Gff4::StructReader::*DwordValueReader)(unsigned int, unsigned int *);

static __forceinline unsigned int ReadExportDword_58F690(Gff4::StructReader *reader, unsigned int id,
                                                         const unsigned int &zero)
{
    void *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadDword(static_cast<unsigned int *>(field), const_cast<unsigned int *>(&zero));
}

// FUNCTION: 0x0058F690
bool GraphicsStructures::ModelHierarchyReader::ReadExport(Gff4::StructReader *structReader, void *nodeBlueprint)
{
    Gff4::StructReader *reader = structReader;
    unsigned int type = ReadExportDword_58F690(reader, 0x185e, 0);
    unsigned int zero;
    if (type != 4 && type != 5)
    {
        if (type != 0x21 && type != 0x22 && type != 0x23)
        {
            ECBase::ECDynArray<ModelExport> *nb = &static_cast<ObjectNodeBlueprint *>(nodeBlueprint)->exportValues;
            unsigned int count = nb->size();
            nb->resize(count + 1);
            ModelExport *__restrict e = &nb->Back();
            e->variableType = type;
            e->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
                0x17a4, ECBase::ECString());
            e->controllerType =
                (reader->*reinterpret_cast<DwordValueReader>(&Gff4::StructReader::ReadDwordById))(0x17a5, &(zero = 0));
            e->valueIndex =
                (reader->*reinterpret_cast<DwordValueReader>(&Gff4::StructReader::ReadDwordById))(0x1882, &(zero = 0));
        }
        else
        {
            unsigned int count = blueprint.Get()->exports.InlineSize();
            blueprint.Get()->exports.resize(count + 1);
            ModelExport *__restrict e = &blueprint.Get()->exports.Back();
            e->variableType = type;
            e->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
                0x17a4, ECBase::ECString());
            e->controllerType = ReadExportDword_58F690(reader, 0x17a5, zero = 0);
            e->valueIndex = ReadExportDword_58F690(reader, 0x1882, zero = 0);
        }
    }
    return true;
}

// FUNCTION: 0x00596540
bool GraphicsStructures::ModelHierarchyReader::FinishBlueprint(
    Multithreading::SynchSafePointer<ObjectBlueprint> *handle)
{
    handle->Get()->readerWord = unk20;
    for (unsigned int i = 0; i < handle->Get()->meshNames.InlineSize(); ++i)
    {
        GraphicsStructuresManager *manager = GraphicsStructuresManager::Get();
        const ECBase::ECString &name = handle->Get()->meshNames[i];
        Multithreading::SynchSafePointer<Mesh> mesh =
            manager->FindOrLoadMesh(const_cast<ECBase::ECString *>(&name), unk20);
        if (mesh.target)
        {
            ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > *meshes = &handle->Get()->meshes;
            meshes->push_back(mesh);
        }
    }
    if (handle->Get()->faceFxActorName.length())
    {
        FacialAnimation::FacialAnimationManager *facial = FacialAnimation::FacialAnimationManager::Get();
        bool create = true;
        handle->Get()->faceFxActor = facial->GetBlueprint(&handle->Get()->faceFxActorName, create);
    }
    ObjectNodeBlueprint *n = handle->Get()->rootNodeBlueprint;
    if (n->IsMesh())
        VisitMeshNode(n->GetMeshBlueprint());
    else if (n->IsBone())
        VisitNodeChildren(n);
    else if (n->IsPointLight())
        VisitChildNode(n->GetPointLightBlueprint());
    else if (n->IsAmbientLight())
        VisitChildNode(n->GetAmbientLightBlueprint());
    else if (n->IsLightProbe())
        VisitLightProbeNode(static_cast<ObjectNodeLightProbeBlueprint *>(n->GetLightProbeBlueprint()));
    else if (n->IsEmitter())
        VisitChildNodeAndFinish(n->GetEmitterBlueprint());
    else if (n->IsEmitterGroup())
        VisitChildNode(n->GetEmitterGroupBlueprint());
    else if (n->IsTerrain())
        VisitChildNode(n->GetTerrainBlueprint());
    else if (n->IsCloth())
        VisitChildNode(n->GetClothBlueprint());
    else if (n->IsWeapontrail())
        VisitNodeChildren(n);
    handle->Get()->rootNodeBlueprint->ComputeBindMatrices(Math::VectorUA4f(true), Vector3::Zero());
    return true;
}

#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

namespace GraphicsStructures
{
// What Gff4::StructReader::GetListPtrById writes: the list's data and the image it lives in.
struct ChildListPtr
{
    unsigned *data;
    Block *block;
    unsigned imageSize;
};
// One element of the list's data: a type word and the offset of the struct.
struct ChildListEntry
{
    unsigned short type;
    unsigned short pad;
    int offset;
};
struct ChildRef : Gff4::GenericRef
{
    __forceinline ChildRef(Block *b, unsigned size, int offset, unsigned type)
    {
        block = b;
        a = offset;
        imageSize = size;
        unkC = type;
    }
};
} // namespace GraphicsStructures
using namespace GraphicsStructures;

// FUNCTION: 0x0058FAC0
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadWeapontrailBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 28;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeWeapontrailBlueprint *node = new ObjectNodeWeapontrailBlueprint;
    if (!node)
        return 0;
    node->name =
        (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    node->name2 =
        (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(6001, ECBase::ECString());
    {
        float def = 0;
        void *f = reader->GetTemplateView().FindFieldById(0x1894);
        node->unk130 = reader->ReadFloat(f, &def);
    }
    {
        float def = 0;
        void *f = reader->GetTemplateView().FindFieldById(0x1895);
        node->unk134 = reader->ReadFloat(f, &def);
    }
    {
        unsigned char b = 0;
        void *f = reader->GetTemplateView().FindFieldById(0x18c4);
        node->flag170 = reader->ReadByte(f, &b) != 0;
    }
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, 6999);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

// FUNCTION: 0x0058FF50
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadSnaptoPointBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 25;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeSnaptoPointBlueprint *node = new ObjectNodeSnaptoPointBlueprint;
    if (!node)
        return 0;
    node->name =
        (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, 6999);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

// FUNCTION: 0x00590CF0
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadUsePointBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 25;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeUsePointBlueprint *node = new ObjectNodeUsePointBlueprint;
    if (!node)
        return 0;
    node->name =
        (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, 6999);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

// FUNCTION: 0x00591070
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadEmitterGroupBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 29;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeEmitterGroupBlueprint *node = new ObjectNodeEmitterGroupBlueprint;
    if (!node)
        return 0;
    node->name =
        (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    node->name2 =
        (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(6001, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, 6999);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

static __forceinline void *FindField_5902D0(Gff4::StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

// FUNCTION: 0x005902D0
bool GraphicsStructures::ModelHierarchyReader::ReadEmitterSplatParams(Gff4::StructReader *reader,
                                                                      ObjectNodeEmitterBlueprint *emitterBlueprint)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 30;
        path = &fieldIds;
        path->push_back(tag);
    }
    // One scratch word serves as every field's default value and as the list counter.
    union Scratch {
        float f;
        unsigned d;
        unsigned char b;
        unsigned remaining;
    };
    Scratch &scratch = *reinterpret_cast<Scratch *>(&emitterBlueprint);
    ObjectNodeEmitterBlueprint *__restrict node = emitterBlueprint;
    {
        void *field;
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, 0x18a6);
        node->splat.width = reader->ReadFloat(field, &scratch.f);
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, 0x18a7);
        node->splat.height = reader->ReadFloat(field, &scratch.f);
        scratch.d = 0;
        field = FindField_5902D0(reader, 0x18a8);
        node->splat.gridColumns = reader->ReadDword((unsigned *)field, &scratch.d);
        scratch.d = 0;
        field = FindField_5902D0(reader, 0x18a9);
        node->splat.gridRows = reader->ReadDword((unsigned *)field, &scratch.d);
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, 0x18aa);
        node->splat.rotationRange = reader->ReadFloat(field, &scratch.f);
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, 0x18ab);
        node->splat.lifetime = reader->ReadFloat(field, &scratch.f);
    }
    node->splat.name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        0x18b4, ECBase::ECString());
    {
        struct Vec4
        {
            float x, y, z, w;
        };
        Vec4 one = {1.0f, 1.0f, 1.0f, 1.0f};
        Gff4::TemplateView ref;
        unsigned *v = (unsigned *)reader->ReadVector4ById(&ref, 0x18c8, &one);
        ((unsigned *)&node->splat.colourMultiplier.x)[0] = v[0];
        _ReadWriteBarrier();
        ((unsigned *)&node->splat.colourMultiplier.x)[1] = v[1];
        _ReadWriteBarrier();
        ((unsigned *)&node->splat.colourMultiplier.x)[2] = v[2];
        _ReadWriteBarrier();
        ((unsigned *)&node->splat.colourMultiplier.x)[3] = v[3];
    }
    {
        void *field;
        scratch.b = 0;
        field = FindField_5902D0(reader, 0x18ac);
        node->splat.flip.flag0 = reader->ReadByte(field, &scratch.b);
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, 0x18ad);
        node->splat.flip.unk4 = reader->ReadFloat(field, &scratch.f);
        scratch.b = 0;
        field = FindField_5902D0(reader, 0x18ae);
        node->splat.flip.flag1 = reader->ReadByte(field, &scratch.b);
        scratch.b = 0;
        field = FindField_5902D0(reader, 0x18af);
        node->splat.flip.flag2 = reader->ReadByte(field, &scratch.b);
        scratch.b = 0;
        field = FindField_5902D0(reader, 0x18b0);
        node->splat.flip.flag3 = reader->ReadByte(field, &scratch.b) != 0;
        scratch.b = 0;
        field = FindField_5902D0(reader, 0x18c5);
        node->splat.flip.flag8 = reader->ReadByte(field, &scratch.b) != 0;
        {
            ChildListPtr list;
            reader->GetListPtrById(&list, 0x1b57);
            unsigned count = list.data ? *list.data : 0;
            _ReadBarrier();
            if (count > 0)
            {
                unsigned short *e = (unsigned short *)(list.data + 1);
                scratch.remaining = count;
                do
                {
                    int dataOffset = *(int *)(e + 2);
                    _ReadBarrier();
                    Gff4::StructReader sub;
                    ChildRef(list.block, list.imageSize, dataOffset, *e).GetStructReader((unsigned int *)&sub);
                    int label = sub.GetTemplateView().GetLabel();
                    switch (label)
                    {
                    case 0x70616d61:
                        ReadNodeAgeMaps(&sub, node, &node->splat.list);
                        break;
                    case 0x74727078:
                        ReadExport(&sub, node);
                        break;
                    }
                    e += 4;
                    --scratch.remaining;
                } while (scratch.remaining);
            }
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return true;
}

#pragma intrinsic(_WriteBarrier, _ReadBarrier)

// The list header GetListPtrById fills in: the count-prefixed (type, offset) table and its image.
struct ListPtr_58FAC0
{
    const unsigned int *data;
    Block *block;
    unsigned int size;
    unsigned int Count() const
    {
        return data ? *data : 0;
    }
    __forceinline Gff4::GenericRef GetElement(const unsigned int *p) const
    {
        unsigned int offset = p[1];
        _ReadBarrier();
        Gff4::GenericRef r;
        r.block = block;
        r.imageSize = size;
        r.a = offset;
        r.unkC = (unsigned short)p[0];
        return r;
    }
    __forceinline Gff4::GenericRef GetElement(const unsigned int *p, unsigned int imageSize) const
    {
        unsigned int offset = p[1];
        _ReadBarrier();
        Gff4::GenericRef r;
        r.block = block;
        r.imageSize = imageSize;
        r.a = offset;
        r.unkC = (unsigned short)p[0];
        return r;
    }
};

typedef ECBase::ECString (Gff4::StructReader::*StringReader_58FAC0)(unsigned int, const ECBase::ECString &);

// FUNCTION: 0x005927B0
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadTerrainBlueprint(
    Gff4::StructReader *reader)
{
    fieldIds.push_back(12);
    ObjectNodeTerrainBlueprint *node = new ObjectNodeTerrainBlueprint;
    if (node == 0)
        return 0;
    node->name = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        6000, ECBase::ECString());
    node->name0 = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        6004, ECBase::ECString());
    node->name1 = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        6001, ECBase::ECString());
    node->name2 = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        6002, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ListPtr_58FAC0 list;
    reader->GetListPtrById(&list, 6999);
    unsigned int n = list.Count();
    _WriteBarrier();
    if (n > 0)
    {
        const unsigned int *p = list.data + 1;
        unsigned int remaining = n;
        unsigned int imageSize = list.size;
        do
        {
            Gff4::StructReader sub;
            list.GetElement(p, imageSize).GetStructReader(reinterpret_cast<unsigned int *>(&sub));
            unsigned int label = sub.GetTemplateView().GetLabel();
            switch (label)
            {
            case 0x72747461:
                goto checkChild;
            case 0x65646f6e:
                child = ReadBoneBlueprint(&sub);
                break;
            case 0x61746f72:
                ReadNodeRotation(&sub, node);
                break;
            case 0x676d656e:
                child = ReadEmitterGroupBlueprint(&sub);
                break;
            case 0x67746d65:
                child = ReadEmitterTargetBlueprint(&sub);
                break;
            case 0x6868736d:
                child = ReadMeshBlueprint(&sub);
                break;
            case 0x6e72746e:
                child = ReadTerrainBlueprint(&sub);
                break;
            case 0x6c737274:
                ReadNodeTranslation(&sub, node);
                break;
            case 0x6c727477:
                child = ReadWeapontrailBlueprint(&sub);
                break;
            case 0x70616e73:
                child = ReadSnaptoPointBlueprint(&sub);
                break;
            case 0x72706c6e:
                child = ReadLightProbeBlueprint(&sub);
                break;
            case 0x70727375:
                child = ReadUsePointBlueprint(&sub);
                break;
            case 0x746c616e:
                child = ReadAmbientLightBlueprint(&sub);
                break;
            case 0x746c636e:
                child = ReadClothBlueprint(&sub);
                break;
            case 0x746c706e:
                child = ReadPointLightBlueprint(&sub);
                break;
            case 0x74737263:
                child = ReadCrustBlueprint(&sub);
                break;
            case 0x74727078:
                ReadExport(&sub, node);
                break;
            case 0x746d656e:
                child = ReadEmitterBlueprint(&sub);
                break;
            }
        checkChild:
            if (child != 0)
            {
                node->children.push_back(child);
                child = 0;
            }
            p += 2;
        } while (--remaining != 0);
    }
    fieldIds.pop_back();
    return node;
}

// FUNCTION: 0x00593F20
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadLightProbeBlueprint(
    Gff4::StructReader *reader)
{
    fieldIds.push_back(5);
    ObjectNodeLightProbeBlueprint *node = new ObjectNodeLightProbeBlueprint;
    if (node == 0)
        return 0;
    node->name = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        6000, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ListPtr_58FAC0 list;
    reader->GetListPtrById(&list, 6999);
    unsigned int n = list.Count();
    _WriteBarrier();
    if (n > 0)
    {
        const unsigned int *p = list.data + 1;
        unsigned int remaining = n;
        do
        {
            Gff4::StructReader sub;
            list.GetElement(p).GetStructReader(reinterpret_cast<unsigned int *>(&sub));
            unsigned int label = sub.GetTemplateView().GetLabel();
            switch (label)
            {
            case 0x6c66726e:
                ReadLightProbeEnvMapNode(&sub, node);
                break;
            case 0x7272696e:
                ReadLightProbeIrradianceNode(&sub, node);
                break;
            case 0x72747461:
                goto checkChild;
            case 0x65646f6e:
                child = ReadBoneBlueprint(&sub);
                break;
            case 0x61746f72:
                ReadNodeRotation(&sub, node);
                break;
            case 0x676d656e:
                child = ReadEmitterGroupBlueprint(&sub);
                break;
            case 0x67746d65:
                child = ReadEmitterTargetBlueprint(&sub);
                break;
            case 0x6868736d:
                child = ReadMeshBlueprint(&sub);
                break;
            case 0x6e72746e:
                child = ReadTerrainBlueprint(&sub);
                break;
            case 0x6c737274:
                ReadNodeTranslation(&sub, node);
                break;
            case 0x6c727477:
                child = ReadWeapontrailBlueprint(&sub);
                break;
            case 0x70616e73:
                child = ReadSnaptoPointBlueprint(&sub);
                break;
            case 0x72706c6e:
                child = ReadLightProbeBlueprint(&sub);
                break;
            case 0x70727375:
                child = ReadUsePointBlueprint(&sub);
                break;
            case 0x746c616e:
                child = ReadAmbientLightBlueprint(&sub);
                break;
            case 0x746c636e:
                child = ReadClothBlueprint(&sub);
                break;
            case 0x746c706e:
                child = ReadPointLightBlueprint(&sub);
                break;
            case 0x74737263:
                child = ReadCrustBlueprint(&sub);
                break;
            case 0x74727078:
                ReadExport(&sub, node);
                break;
            case 0x746d656e:
                child = ReadEmitterBlueprint(&sub);
                break;
            }
        checkChild:
            if (child != 0)
            {
                node->children.push_back(child);
                child = 0;
            }
            p += 2;
        } while (--remaining != 0);
    }
    fieldIds.pop_back();
    return node;
}
