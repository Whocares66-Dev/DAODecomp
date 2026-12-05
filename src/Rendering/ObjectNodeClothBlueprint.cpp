// The original translation unit of the object 0x005B35C0..0x005B3AF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include <vector>
namespace GraphicsStructures
{
class ClothAttachment;
}
template <> std::vector<GraphicsStructures::ClothAttachment>::~vector();
#include "GraphicsStructures/ClothDescription.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include <new>
#include "Physics/MemoryStream.h"

__forceinline void GraphicsStructures::ClothDescription::SetDefaults()
{
    unk00 = 0.0f;
    unk04 = 0.0f;
    unk08 = 0.0f;
    unk10 = 0.0f;
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk1c = 1.0f;
    thickness = 0.01f;
    solverIterations = 5;
    density = 1.0f;
    bendingStiffness = 1.0f;
    stretchingStiffness = 1.0f;
    dampingCoefficient = 0.5f;
    friction = 0.5f;
    pressure = 1.0f;
    tearFactor = 1.5f;
    collisionResponseCoefficient = 0.2f;
    attachmentResponseCoefficient = 0.2f;
    attachmentTearFactor = 1.5f;
    externalAccelerationX = 0.0f;
    externalAccelerationY = 0.0f;
    externalAccelerationZ = 0.0f;
    unk68 = 2;
    groupsMaskBits = 0;
    wakeUpCounter = 0.3999999761581421f;
    flags = 0;
    unk74 = 0;
    sleepLinearVelocity = -1.0f;
    windEnabled = 1;
    windSpace = 0;
    windDirectionX = 1.0f;
    windDirectionY = 0.0f;
    windDirectionZ = 0.0f;
    windChannelResponse = 0.0f;
    windChannelRateLimit = 0.0f;
    windStrength = 0.0f;
    gustStrengthMin = 0.0f;
    gustStrengthMax = 0.0f;
    gustDurationMin = 0.0f;
    gustDurationMax = 0.0f;
    gustIntervalMin = 0.0f;
    gustIntervalMax = 0.0f;
    gustDirectionChange = 0.0f;
    gustAxisRatioX = 0.0f;
    gustAxisRatioY = 0.0f;
    gustAxisRatioZ = 0.0f;
    scaleStrengthByWorldWind = 1;
    useWorldWindDirection = 1;
    worldWindSamplePeriod = 10000.0f;
    useWorldWindParameters = 1;
}

// FUNCTION: 0x005B35C0
GraphicsStructures::ObjectNodeClothBlueprint::ObjectNodeClothBlueprint()
{
    b184 = 0;
    i190 = 0;
}

// FUNCTION: 0x005B3650
GraphicsStructures::ObjectNodeCloth *__cdecl CreateObjectNodeCloth(
    void *memory, GraphicsStructures::Object *owner, GraphicsStructures::ObjectNodeClothBlueprint *blueprint)
{
    return new (memory) GraphicsStructures::ObjectNodeCloth(owner, blueprint);
}

// FUNCTION: 0x005B36B0
unsigned GraphicsStructures::ObjectNodeClothBlueprint::GetNodeSize()
{
    return 1472;
}

// FUNCTION: 0x005B36C0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeClothBlueprint::Instantiate(
    char **cursor, void *context, Object *owner, Object *target, ObjectBlueprint *objectBlueprint, int *readerWord)
{
    i190 = reinterpret_cast<int>(readerWord);
    if (sim == 0)
    {
        return 0;
    }
    ObjectNodeCloth *node = CreateObjectNodeCloth(*cursor, owner, this);
    *cursor += sizeof(ObjectNodeCloth);
    bool tearable = ((static_cast<unsigned>(clothDesc->flags) >> 12) & 1) != 0;
    if (!node->SetRestMesh(reinterpret_cast<int>(readerWord), sim, tearable))
    {
        if (node != 0)
        {
            node->~ObjectNodeCloth();
            *cursor -= sizeof(ObjectNodeCloth);
        }
        return 0;
    }

    node->SetWindEnabled(clothDesc->windEnabled);
    node->SetWindSpace(clothDesc->windSpace);
    ClothWind *wind = &node->wind;
    wind->SetDirection(const_cast<float *>(&clothDesc->windDirectionX));
    wind->SetChannelResponse(clothDesc->windChannelResponse, clothDesc->windChannelRateLimit);
    wind->SetStrength(clothDesc->windStrength);
    wind->SetGustStrengthRange(clothDesc->gustStrengthMin, clothDesc->gustStrengthMax);
    wind->SetGustDurationRange(clothDesc->gustDurationMin, clothDesc->gustDurationMax);
    wind->SetGustIntervalRange(clothDesc->gustIntervalMin, clothDesc->gustIntervalMax);
    wind->SetGustDirectionChange(clothDesc->gustDirectionChange, &clothDesc->gustAxisRatioX);
    wind->SetWorldWindSamplePeriod(clothDesc->worldWindSamplePeriod);
    wind->SetUseWorldWindDirection(clothDesc->useWorldWindDirection);
    wind->SetScaleStrengthByWorldWind(clothDesc->scaleStrengthByWorldWind);
    wind->SetUseWorldWindParameters(clothDesc->useWorldWindParameters);
    wind->Reset();
    node->blueprintFlag = b184;
    node->CreateMaterialInstance(&w14C);
    InitNode(owner, context, node, reinterpret_cast<void *>(i190));
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child =
            children[i]->Instantiate(cursor, context, owner, target, objectBlueprint, reinterpret_cast<int *>(i190));
        if (child != 0)
        {
            node->AddChild(child);
        }
    }
    owner->AddRenderableNode(node);
    return node;
}

// FUNCTION: 0x005B3980
GraphicsStructures::ClothDescription::~ClothDescription()
{
    delete clothMeshStream;
}

// FUNCTION: 0x005B3A00
GraphicsStructures::ObjectNodeClothBlueprint::~ObjectNodeClothBlueprint()
{
    if (clothDesc)
    {
        delete clothDesc;
        clothDesc = 0;
    }
    if (sim)
    {
        delete sim;
        sim = 0;
    }
}
