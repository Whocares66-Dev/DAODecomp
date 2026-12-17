// The original translation unit of the object 0x005B35C0..0x005B3AF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include <vector>
#include "GraphicsStructures/ClothDescription.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include <new>
#include "Physics/MemoryStream.h"

// FUNCTION: 0x005B35C0
GraphicsStructures::ObjectNodeClothBlueprint::ObjectNodeClothBlueprint()
{
    castRuntimeShadow = 0;
    driver = 0;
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
    char **cursor, unsigned int *context, Object *owner, Object *target, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *graphicsDriver)
{
    driver = graphicsDriver;
    if (sim == 0)
    {
        return 0;
    }
    ObjectNodeCloth *node = CreateObjectNodeCloth(*cursor, owner, this);
    *cursor += sizeof(ObjectNodeCloth);
    bool tearable = ((clothDesc->flags >> 12) & 1) != 0;
    if (!node->SetRestMesh(graphicsDriver, sim, tearable))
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
    wind->SetDirection(&clothDesc->windDirection);
    wind->SetChannelResponse(clothDesc->windChannelResponse, clothDesc->windChannelRateLimit);
    wind->SetStrength(clothDesc->windStrength);
    wind->SetGustStrengthRange(clothDesc->gustStrengthMin, clothDesc->gustStrengthMax);
    wind->SetGustDurationRange(clothDesc->gustDurationMin, clothDesc->gustDurationMax);
    wind->SetGustIntervalRange(clothDesc->gustIntervalMin, clothDesc->gustIntervalMax);
    wind->SetGustDirectionChange(clothDesc->gustDirectionChange, &clothDesc->gustAxisRatio);
    wind->SetWorldWindSamplePeriod(clothDesc->worldWindSamplePeriod);
    wind->SetUseWorldWindDirection(clothDesc->useWorldWindDirection);
    wind->SetScaleStrengthByWorldWind(clothDesc->scaleStrengthByWorldWind);
    wind->SetUseWorldWindParameters(clothDesc->useWorldWindParameters);
    wind->Reset();
    node->blueprintFlag = castRuntimeShadow;
    node->CreateMaterialInstance(materialName);
    InitNode(owner, context, node, driver);
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, context, owner, target, objectBlueprint, driver);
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
