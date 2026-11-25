// Candidate for 0x0064D730 GameModePregame::Clone. Check: python tools/daocheck.py <this file>

#include "GameModePregame.h"

// FUNCTION: 0x0064D730
SmartData::SmartObject* GameModePregame::Clone()
{
    return new GameModePregame(*this);
}
