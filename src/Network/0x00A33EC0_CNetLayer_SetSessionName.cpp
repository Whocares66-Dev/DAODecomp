// Candidate for 0x00A33EC0 CNetLayer::SetSessionName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



#define DAOH_NOUNION
#define DAOH_NOUNION_PAD
#include <CNetLayer.h>

// FUNCTION: 0x00A33EC0
ECBase::ECString& CNetLayer::SetSessionName(const ECBase::ECString& name)
{
    return sessionName = name;
}
