#include "GraphicsStructures/ObjectNodePointLight.h"
#include "Animation/RandomWaveController.h"
#include <new>

// FUNCTION: 0x0055F1E0
void GraphicsStructures::ObjectNodePointLightBlueprint::GetMemoryFootprint(int *outBytes, int *outSecondBytes)
{
    int *p1 = outBytes;
    int *p2 = outSecondBytes;
    *p1 = 0;
    *p2 = 0;
    *p1 += sizeof(ObjectNodePointLightBlueprint);
    ObjectNodeBlueprint::GetMemoryFootprint((int *)&outBytes, (int *)&outSecondBytes);
    *p1 += (int)outBytes;
    *p2 += (int)outSecondBytes;
}

// FUNCTION: 0x0055F220
void *__cdecl GraphicsStructures::ObjectNodePointLightBlueprint::ConstructNode(void *memory, void *owner,
                                                                               void *blueprint)
{
    return new (memory) ObjectNodePointLight((Object *)owner, (ObjectNodeBlueprint *)blueprint);
}

// FUNCTION: 0x0055F380
GraphicsStructures::ObjectNodePointLightBlueprint::ObjectNodePointLightBlueprint() : color(0.0f, 0.0f, 0.0f, 0.0f)
{
    radius = 0.0f;
    affectDomain = 0;
    flicker[0] = 0.0f;
    isStatic = false;
    version = false;
    flicker[1] = 1.0f;
    useVariationTint = false;
    flicker[2] = 0.0f;
}

// FUNCTION: 0x0055F3E0
unsigned GraphicsStructures::ObjectNodePointLightBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodePointLight);
}

// FUNCTION: 0x0055F3F0
unsigned char GraphicsStructures::ObjectNodePointLightBlueprint::GetUseVariationTint()
{
    return useVariationTint;
}

// FUNCTION: 0x0055F400
GraphicsStructures::ObjectNodePointLightBlueprint::~ObjectNodePointLightBlueprint()
{
}

// FUNCTION: 0x0055FAC0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodePointLightBlueprint::Instantiate(
    char **cursor, void *context, Object *volatile object, Object *crustTarget, ObjectBlueprint *objectBlueprint,
    int *readerWord)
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
