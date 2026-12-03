#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include "GraphicsStructures/ClothDescription.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectNodeCloth.h"

#include <new>

// FUNCTION: 0x005B35C0
GraphicsStructures::ObjectNodeClothBlueprint::ObjectNodeClothBlueprint()
{
    b184 = 0;
    i190 = 0;
}

// FUNCTION: 0x005B36B0
unsigned GraphicsStructures::ObjectNodeClothBlueprint::GetNodeSize()
{
    return 1472;
}

// FUNCTION: 0x005B3650
GraphicsStructures::ObjectNodeCloth *__cdecl CreateObjectNodeCloth(
    void *memory, GraphicsStructures::Object *owner, GraphicsStructures::ObjectNodeClothBlueprint *blueprint)
{
    return new (memory) GraphicsStructures::ObjectNodeCloth(owner, blueprint);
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
