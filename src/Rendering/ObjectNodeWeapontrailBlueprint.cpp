#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"

// FUNCTION: 0x0058C080
GraphicsStructures::ObjectNodeWeapontrailBlueprint::ObjectNodeWeapontrailBlueprint()
{
    flag170 = false;
}

// FUNCTION: 0x0058C0F0
GraphicsStructures::ObjectNodeWeapontrailBlueprint::~ObjectNodeWeapontrailBlueprint()
{
}

// FUNCTION: 0x0058C170
unsigned char GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetUseVariationTint()
{
    return flag170;
}

// FUNCTION: 0x005B0C60
unsigned GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetNodeSize()
{
    return 480;
}
