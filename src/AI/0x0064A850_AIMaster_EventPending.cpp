// Candidate for 0x0064A850 AIMaster::EventPending. Check: python tools/daocheck.py <this file>

#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)
#include "AIEventList.h"


namespace EC {

}

#include "CClientExoApp.h"



#include "AIMaster.h"


// FUNCTION: 0x0064A850
int AIMaster::EventPending(int param_1, int param_2)
{
    if (eventQueue.IsEmpty() == 1) {
        return 0;
    }
    int* pv = (int*)eventQueue.GetFrontValue();
    int b = pv[2];
    int a = pv[1];
    EC::WorldTimer* wt = g_clientExoApp->worldTimer;
    int r = wt->CompareTimes(a, b, param_1, param_2);
    return r <= 0;
}
