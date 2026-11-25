// Candidate for 0x005DDB00 CClientOptions::GetGamma. Check: python tools/daocheck.py <this file>

#include "Stub.h"

#include "CClientOptions.h"


// FUNCTION: 0x005DDB00
float CClientOptions::GetGamma()
{
    double d = gamma.Get();
    if (d < 0.5) {
        d = gamma.Get();
        return (float)(d + 0.5);
    }
    d = gamma.Get();
    return (float)((d - 0.5) * 4.0 + 1.0);
}
