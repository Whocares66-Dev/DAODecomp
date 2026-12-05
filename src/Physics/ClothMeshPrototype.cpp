#include "PCH/PhysicsPCH.h"
#include "Physics/ClothMeshPrototype.h"

// From src/Physics/0x00597B00_Physics_ClothMeshPrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x00597B00
void Physics::ClothMeshPrototype::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x38;
}

Physics::ClothMeshPrototype *CreateClothMeshPrototypeForVerification()
{
    return new Physics::ClothMeshPrototype;
}
