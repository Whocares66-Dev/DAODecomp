// Candidate for 0x00A5CAB0 AnimBase::IsLodRequested. Check: python tools/daocheck.py <this file>

#include "AnimBase.h"


// FUNCTION: 0x00A5CAB0
bool AnimBase::IsLodRequested(unsigned int level)
{
    return (requestedLodMask & (1u << level)) != 0;
}
