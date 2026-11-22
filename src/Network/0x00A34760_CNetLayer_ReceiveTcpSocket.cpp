// Candidate for 0x00A34760 CNetLayer::ReceiveTcpSocket. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)

#include <CNetLayer.h>

// FUNCTION: 0x00A34760
int CNetLayer::ReceiveTcpSocket(void* socketIndex, void* buffer, void* length)
{
    return internal->ReceiveTcpSocket(static_cast<int*>(socketIndex), static_cast<char**>(buffer), static_cast<int*>(length));
}
