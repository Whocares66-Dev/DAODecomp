#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include "GraphicsStructures/ClothDescription.h"
#include "GraphicsStructures/MeshChunk.h"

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
