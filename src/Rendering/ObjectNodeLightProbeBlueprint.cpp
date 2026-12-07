// The original translation unit of the object 0x0055F460..0x0055FFE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/Texture.h"
#include "Resources.h"
#include "TexManager/TextureManager.h"
#include "WideStringStream.h"
#include "dao_vc8_intrin.h"
#include <new>
#include "GraphicsStructures/ZeroVector4.h"


extern const unsigned int DAT_00AF046C;

#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "Animation/RandomWaveController.h"

// FUNCTION: 0x0055F460
void GraphicsStructures::ObjectNodeLightProbeBlueprint::ClearIrradiance()
{
    irradianceRed.SetRow(0, const_cast<float *>(&GetZeroVector4()->x));
    irradianceRed.SetRow(1, const_cast<float *>(&GetZeroVector4()->x));
    irradianceRed.SetRow(2, const_cast<float *>(&GetZeroVector4()->x));
    irradianceRed.SetRow(3, const_cast<float *>(&GetZeroVector4()->x));
    irradianceGreen.SetRow(0, const_cast<float *>(&GetZeroVector4()->x));
    irradianceGreen.SetRow(1, const_cast<float *>(&GetZeroVector4()->x));
    irradianceGreen.SetRow(2, const_cast<float *>(&GetZeroVector4()->x));
    irradianceGreen.SetRow(3, const_cast<float *>(&GetZeroVector4()->x));
    irradianceBlue.SetRow(0, const_cast<float *>(&GetZeroVector4()->x));
    irradianceBlue.SetRow(1, const_cast<float *>(&GetZeroVector4()->x));
    irradianceBlue.SetRow(2, const_cast<float *>(&GetZeroVector4()->x));
    irradianceBlue.SetRow(3, const_cast<float *>(&GetZeroVector4()->x));
}

// FUNCTION: 0x0055F710
void GraphicsStructures::ObjectNodeLightProbeBlueprint::CollectResourceFootprint(Graphics::MemoryFootprintTally *collector)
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

// FUNCTION: 0x0055F7E0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeAmbientLightBlueprint::Instantiate(
    char **cursor, void *aux, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint, Graphics::GraphicsDriver *arg6)
{
    ObjectNodeAmbientLight *node = static_cast<ObjectNodeAmbientLight *>(ConstructNode(*cursor, owner, this));
    *cursor += sizeof(ObjectNodeAmbientLight);
    memcpy(node->color.v, &color.x, sizeof(node->color.v));
    InitNode(owner, aux, node, arg6);
    node->instantiated = 1;
    node->useVariationTint = GetUseVariationTint();

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNodeBlueprint *blueprint = children[i];
        ObjectNode *child = blueprint->Instantiate(cursor, aux, owner, crustTarget, objectBlueprint, arg6);
        if (child)
            node->AddChild(child);
    }
    owner->AddLightNode(static_cast<ILight *>(node));
    return node;
}

// FUNCTION: 0x0055F910
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeLightProbeBlueprint::Instantiate(
    char **cursor, void *context, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint, Graphics::GraphicsDriver *readerWord)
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

// FUNCTION: 0x0055FAC0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodePointLightBlueprint::Instantiate(
    char **cursor, void *context, Object *volatile object, Object *crustTarget, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *readerWord)
{
    Object *o = object;
    ObjectNodePointLight *node = static_cast<ObjectNodePointLight *>(ConstructNode(*cursor, o, this));
    *cursor = *cursor + sizeof(ObjectNodePointLight);
    node->SetColor(&color.x);
    node->radius = radius;
    node->affectDomain = affectDomain;
    const int id = mmhId;
    node->mmhId = id;
    bool flag = canBeOccluded;
    node->canBeOccluded = flag;
    flag = version;
    node->version = flag;
    unsigned char tint = GetUseVariationTint();
    void *aux = context;
    node->useVariationTint = tint;
    InitNode(o, aux, node, readerWord);
    node->instantiated = 1;

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, context, o, crustTarget, objectBlueprint, readerWord);
        if (child)
            node->AddChild(child);
    }
    if (flicker[0] > 0.0f)
    {
        Animation::ProceduralController **controller = new (&readerWord) Animation::ProceduralController *;
        o->controllers.push_back(*controller = new Animation::RandomWaveController<float>(
                                     &node->flickerMultiplier, &node->flickerMultiplier, flicker[0], flicker[1],
                                     flicker[2]));
    }
    o->AddLightNode(static_cast<ILight *>(node));
    return node;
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
