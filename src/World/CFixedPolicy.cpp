#include "../../include/CFixedPolicy.h"

// From src/World/0x005CB850_CFixedPolicy_Decide.cpp
// FUNCTION: 0x005CB850
void CFixedPolicy::Decide(void* layout, void* viewer, void* chunk, int* outState)
{
    *outState = unk8;
}

CFixedPolicy* CreateCFixedPolicyForVerification()
{
    return new CFixedPolicy;
}
