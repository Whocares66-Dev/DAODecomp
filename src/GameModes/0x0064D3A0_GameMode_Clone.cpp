#include "GameMode.h"

// FUNCTION: 0x0064D3A0
SmartData::SmartObject* GameMode::Clone()
{
    return new GameMode(*this);
}
