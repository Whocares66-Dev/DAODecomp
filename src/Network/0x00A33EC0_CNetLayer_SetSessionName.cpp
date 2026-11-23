#include "VC8StringOperations.h"
// Candidate for 0x00A33EC0 CNetLayer::SetSessionName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



#define DAOH_NOUNION
#define DAOH_NOUNION_PAD
#define DAOH_HAS_std_wstring
#include <CNetLayer.h>

// FUNCTION: 0x00A33EC0
std::wstring& CNetLayer::SetSessionName(const std::wstring& name)
{
    return sessionName = name;
}
