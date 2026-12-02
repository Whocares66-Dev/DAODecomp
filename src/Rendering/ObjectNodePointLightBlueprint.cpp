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
