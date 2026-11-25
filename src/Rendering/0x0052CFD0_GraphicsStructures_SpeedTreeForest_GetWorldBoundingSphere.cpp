#include "GraphicsStructures/SpeedTreeForest.h"

// FUNCTION: 0x0052CFD0
unsigned char GraphicsStructures::SpeedTreeForest::GetWorldBoundingSphere(Math::Sphere* sphere)
{
    sphere->operator=(this->bounds);
    return true;
}