// Candidate for 0x00A35700 CNetLayer::GetSessionPageFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <CNetLayer.h>

// FUNCTION: 0x00A35700
unsigned int CNetLayer::GetSessionPageFlag(unsigned int page)
{
    return sessionPageFlags[page];
}
