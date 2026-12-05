#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/CSpeedTreeWind/WindInstance.h"
#include "ECBase/ECDynArrayOps.h"

using namespace GraphicsStructures;

// The shared out-of-line destructor of the oscillation members (the exception funclets call it).
inline GraphicsStructures::CSpeedTreeWind::WindInstance::Oscillation::~Oscillation()
{
}

// Slots 1, 3 and 5: the exe shares these bodies with identical getters (0x00A55CB0 the float at +0x48, 0x00866CA0 the
// dword at +0x8C, 0x0086E100 the dword at +0x94).
float GraphicsStructures::CSpeedTreeWind::WindInstance::GetStrength()
{
    return v44.value;
}

// FUNCTION: 0x0095BA40
GraphicsStructures::CSpeedTreeWind::WindInstance::Smoother::Smoother()
{
    target = 0.0f;
    value = 0.0f;
    previousDelta = 0.0f;
    previousTimeStep = 0.0f;
}

unsigned int GraphicsStructures::CSpeedTreeWind::WindInstance::GetWindMatrixCount()
{
    return windMatrices.count;
}

unsigned int GraphicsStructures::CSpeedTreeWind::WindInstance::GetLeafAngleMatrixCount()
{
    return leafAngleMatrices.count;
}

float GraphicsStructures::CSpeedTreeWind::WindInstance::s_phaseRate = 40.0f;

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
