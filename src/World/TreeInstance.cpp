#include "TreeInstance.h"

// From src/World/0x00A28620_TreeInstance_TreeInstance.cpp
// FUNCTION: 0x00A28620
inline TreeInstance::TreeInstance()
{
    positionX = 0.0f;
    positionY = 0.0f;
    positionZ = 0.0f;
    rotationX = 0.0f;
    rotationY = 0.0f;
    rotationZ = 0.0f;
    rotationW = 1.0f;
    tintRed = 0.0f;
    tintGreen = 0.0f;
    tintBlue = 0.0f;
    tintAlpha = 0.0f;
}

// The exe's empty destructor is the shared bare ret 0x005BDCF0 (annotated in GFxAction_unit.cpp).
TreeInstance::~TreeInstance()
{
}

#include "TreeInstanceArray.h"

TreeInstance TreeInstanceArray::s_default;
