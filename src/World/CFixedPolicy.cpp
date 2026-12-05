#include "PCH/WorldPCH.h"
#include "CFixedPolicy.h"

// From src/World/0x005CB850_CFixedPolicy_Decide.cpp
// FUNCTION: 0x005CB850
void CFixedPolicy::Decide(Layout *layout, EC::ChunkViewer *viewer, Chunk *chunk, int *outState)
{
    *outState = fixedState;
}

CFixedPolicy *CreateCFixedPolicyForVerification()
{
    return new CFixedPolicy;
}
