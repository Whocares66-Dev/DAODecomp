// Candidate for 0x00A33A60 CNetLayer::EndSession.

#include <CNetLayer.h>

// FUNCTION: 0x00A33A60
int CNetLayer::EndSession()
{
    if (sessionOpen == 0)
        return 0;
    sessionOpen = 0;
    return 1;
}
