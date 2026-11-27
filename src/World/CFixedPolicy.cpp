#include "CFixedPolicy.h"

// From src/World/0x005CB850_CFixedPolicy_Decide.cpp
// FUNCTION: 0x005CB850
void CFixedPolicy::Decide(Layout *layout, int viewer, Chunk *chunk,
                          int *outState) {
  *outState = unk8;
}

CFixedPolicy *CreateCFixedPolicyForVerification() { return new CFixedPolicy; }
