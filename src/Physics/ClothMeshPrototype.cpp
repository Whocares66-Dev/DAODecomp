#include "../../include/Physics/ClothMeshPrototype.h"

// From src/Physics/0x00597B00_Physics_ClothMeshPrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x00597B00
void Physics::ClothMeshPrototype::GetMemoryFootprint(unsigned int* size, unsigned int* extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x38;
}

Physics::ClothMeshPrototype* CreateClothMeshPrototypeForVerification()
{
    return new Physics::ClothMeshPrototype;
}
