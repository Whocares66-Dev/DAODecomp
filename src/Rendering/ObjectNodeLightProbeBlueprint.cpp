#include "GraphicsStructures/ObjectNodeLightProbe.h"

#include "Graphics/Texture.h"
#include "Resources.h"
#include "TexManager/TextureManager.h"
#include "WideStringStream.h"
#include <intrin.h>
#include <new>

extern unsigned int DAT_00AF046C;

// The executable calls the float extractor out of line at 0x00454300.
template <> std::wistream &std::wistream::operator>>(float &value);

// FUNCTION: 0x0055F2E0
void *__cdecl GraphicsStructures::ObjectNodeLightProbeBlueprint::ConstructNode(void *memory, void *owner,
                                                                               void *blueprint)
{
    return new (memory) ObjectNodeLightProbe((Object *)owner, (ObjectNodeBlueprint *)blueprint);
}

namespace GraphicsStructures
{
static __forceinline float *GetZeroVector4()
{
    static Math::Vector4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return &s_zero.x;
}
} // namespace GraphicsStructures

// FUNCTION: 0x0055F460
void GraphicsStructures::ObjectNodeLightProbeBlueprint::ClearIrradiance()
{
    irradianceRed.SetRow(0, GetZeroVector4());
    irradianceRed.SetRow(1, GetZeroVector4());
    irradianceRed.SetRow(2, GetZeroVector4());
    irradianceRed.SetRow(3, GetZeroVector4());
    irradianceGreen.SetRow(0, GetZeroVector4());
    irradianceGreen.SetRow(1, GetZeroVector4());
    irradianceGreen.SetRow(2, GetZeroVector4());
    irradianceGreen.SetRow(3, GetZeroVector4());
    irradianceBlue.SetRow(0, GetZeroVector4());
    irradianceBlue.SetRow(1, GetZeroVector4());
    irradianceBlue.SetRow(2, GetZeroVector4());
    irradianceBlue.SetRow(3, GetZeroVector4());
}

// FUNCTION: 0x0055F710
void GraphicsStructures::ObjectNodeLightProbeBlueprint::CollectResourceFootprint(void *collector)
{
    ObjectNodeBlueprint::CollectResourceFootprint(collector);
    if (envMapHandle.target != 0)
    {
        Graphics::Texture *texture = envMapHandle.Get();
        texture->CollectResourceFootprint(reinterpret_cast<int>(collector));
    }
}

// FUNCTION: 0x0055F790
void GraphicsStructures::ObjectNodeLightProbeBlueprint::GetMemoryFootprint(int *outBytes, int *outSecondBytes)
{
    *outBytes = 0;
    *outSecondBytes = 0;
    *outBytes += sizeof(*this);
    *outBytes += envMapName.size() * sizeof(wchar_t);
    int baseBytes;
    int baseSecondBytes;
    ObjectNodeBlueprint::GetMemoryFootprint(&baseBytes, &baseSecondBytes);
    *outBytes += baseBytes;
    *outSecondBytes += baseSecondBytes;
}

// FUNCTION: 0x0055F910
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeLightProbeBlueprint::Instantiate(
    char **cursor, void *context, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint, int *readerWord)
{
    ObjectNodeLightProbe *node = (ObjectNodeLightProbe *)ConstructNode(*cursor, owner, this);
    *cursor = *cursor + sizeof(ObjectNodeLightProbe);
    InitNode(owner, context, node, readerWord);
    node->instantiated = 1;
    node->useVariationTint = GetUseVariationTint();
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNodeBlueprint *child = children[i];
        ObjectNode *c = child->Instantiate(cursor, context, owner, crustTarget, objectBlueprint, readerWord);
        if (c != 0)
        {
            _ReadWriteBarrier();
            node->AddChild(c);
        }
    }
    _ReadWriteBarrier();
    ObjectNodeLightProbe *result = node;
    owner->AddLightNode(&static_cast<ILight &>(*result));
    return result;
}

// FUNCTION: 0x0055FA10
GraphicsStructures::ObjectNodeLightProbeBlueprint::~ObjectNodeLightProbeBlueprint()
{
}

// FUNCTION: 0x0055FA90
unsigned GraphicsStructures::ObjectNodeLightProbeBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodeLightProbe);
}

// FUNCTION: 0x0055FCB0
bool GraphicsStructures::ObjectNodeLightProbeBlueprint::LoadIrradianceFile(const ECBase::ECString &fileName)
{
    Resources res = Resources::Find(fileName, DAT_00AF046C);
    if (res.resource != 0)
    {
        void *data = res.Data();
        int size = res.Size();
        ECBase::ECString text(static_cast<const char *>(data), size);
        WideStringStream ss;
        ss.ResetWideStringStream(text);
        float *p = irradianceRed.Floats();
        int n = 16;
        do
        {
            ss.stream >> *p;
            ++p;
        } while (--n != 0);
        p = irradianceGreen.Floats();
        n = 16;
        do
        {
            ss.stream >> *p;
            ++p;
        } while (--n != 0);
        p = irradianceBlue.Floats();
        n = 16;
        do
        {
            ss.stream >> *p;
            ++p;
        } while (--n != 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x0055FE50
GraphicsStructures::ObjectNodeLightProbeBlueprint::ObjectNodeLightProbeBlueprint()
    : GraphicsStructures::ObjectNodeBlueprint(), envMapHandle(0)
{
    ClearIrradiance();
}

// FUNCTION: 0x0055FED0
void GraphicsStructures::ObjectNodeLightProbeBlueprint::LoadEnvMap(const ECBase::ECString &name)
{
    envMapName = name;
    Multithreading::SynchSafePointer<Graphics::Texture> h = TexManager::TextureManager::Get()->Load(envMapName, 1, 0);
    envMapHandle = h;
    if (envMapHandle.Get()->GetType() != 2)
    {
        typedef TexManager::TextureManager Manager;
        typedef Manager::TexturePtr (Manager::*LoadTexture)(const ECBase::ECString &, int, unsigned char);
        h = (Manager::Get()->*static_cast<LoadTexture>(&Manager::Load))(L"bad_cubemap", 1, 0);
        envMapHandle = h;
    }
}
