// Candidate for 0x00A33ED0 CNetLayer::GetLocalPort. Check: python tools/daocheck.py <this file>

#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)
extern int DAT_00B58E00;



#include <CNetLayer.h>

// FUNCTION: 0x00A33ED0
int CNetLayer::GetLocalPort()
{
    return internal->GetBoundPort(DAT_00B58E00);
}
