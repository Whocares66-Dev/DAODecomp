// Candidate for 0x00A338E0 CNetLayer::GetLocalAddressString. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)


#include <CNetLayer.h>

// FUNCTION: 0x00A338E0
void* CNetLayer::GetLocalAddressString(int kind, unsigned int index)
{
    return internal->GetLocalAddressString(kind, index);
}
