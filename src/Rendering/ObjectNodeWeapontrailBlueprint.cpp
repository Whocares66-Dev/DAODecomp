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

// FUNCTION: 0x005B18A0
void GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetMemoryFootprint(int* size, int* shared)
{
    int a;
    int b;
    *size = 0;
    *shared = 0;
    *size = *size + 0x180;
    int sizeWithFirstName = *size + name_138.size() * sizeof(wchar_t);
    *size = sizeWithFirstName;
    *size = sizeWithFirstName + name2.size() * sizeof(wchar_t);
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size = *size + a;
    *shared = *shared + b;
}
