#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)
typedef unsigned long DWORD;
extern "C" DWORD __stdcall GetTickCount(void);



#include "CNetLayer.h"


// FUNCTION: 0x00A33B50
int CNetLayer::UpdateSessionEntryPing(unsigned int index)
{
    if (sessionListingActive == 0)
        return 0;
    if (sessionEntries[index].pingStarted == 0) {
        unsigned int k = 0;
        sessionEntries[index].pingStarted = 1;
        for (k = 0; k < 4; k++) {
            if (k < 4) sessionEntries[index].pingSendTicks[k] = 0xffffffff;
            if (k < 4) sessionEntries[index].pingReplyTicks[k] = 0xffffffff;
        }
        sessionEntries[index].pingDeadlineTick = 0xffffffff;
        return 1;
    }
    DWORD now = GetTickCount();
    for (unsigned int k = 0; k < 4; k++) {
        if (now > sessionEntries[index].pingDeadlineTick) {
            if (k < 4)
                sessionEntries[index].pingReplyTicks[k] = 0xffffffff;
            RecordSessionEntryPing(index);
            UpdateSessionEntryPing(index);
        }
    }
    return 1;
}
