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
