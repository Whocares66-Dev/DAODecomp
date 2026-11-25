#include "GameMode.h"

// FUNCTION: 0x0064D3A0
void* GameMode::Clone()
{
    return new GameMode(*this);
}
