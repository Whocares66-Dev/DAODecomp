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
    node->localRot[0] = p[0];
    node->localRot[1] = p[1];
    node->localRot[2] = p[2];
    node->localRot[3] = p[3];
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
// out of line in the exe (0x0087B6B0 size, 0x0058E370 resize, 0x0058D1E0 back)
template <> unsigned int std::vector<GraphicsStructures::ModelExport>::size() const;
template <> void std::vector<GraphicsStructures::ModelExport>::resize(unsigned int count);
template <> GraphicsStructures::ModelExport &ECBase::ECDynArray<GraphicsStructures::ModelExport>::Back();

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

static __forceinline void *FindField_5902D0(Gff4::StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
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
