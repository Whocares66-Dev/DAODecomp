// Candidate for 0x0064ACE0 AIMaster::AddEventDeltaTime.

#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)

#include "CClientExoApp.h"



#include "AIMaster.h"


// FUNCTION: 0x0064ACE0
int AIMaster::AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6)
{
    int outMs;
    int outDay;
    unsigned int curMs;
    int curDay;
    g_clientExoApp->worldTimer->WorldTime(&curDay, &curMs);
    EC::WorldTimer* wt = g_clientExoApp->worldTimer;
    if (wt->AddTime(curDay, curMs, days, ms, &outDay, &outMs) == 0) {
        if ((unsigned)ms > 0u) {
            return AddEventLater(outDay, outMs, a3, a4, a5, a6);
        }
        return AddEventNow(outDay, outMs, a3, a4, a5, a6);
    }
    return 0;
}
