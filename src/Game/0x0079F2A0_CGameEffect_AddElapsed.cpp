
#include "CGameEffect.h"

// FUNCTION: 0x0079F2A0
void CGameEffect::AddElapsed(int delta)
{
    elapsed = (duration < elapsed + delta) ? duration : elapsed + delta;
}
