#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)
extern int DAT_00b58df4;

#include <CNetLayer.h>

// FUNCTION: 0x00A33D90
void CNetLayer::ClearSessionPageMarks(unsigned int page)
{
    unsigned int i = sessionPageSize * page;
    if (i <= pageMarkLimit[page]) {
        do {
            if (sessionEntries[i].endpointId != DAT_00b58df4)
                sessionEntries[i].mark = 0;
            ++i;
        } while (i <= pageMarkLimit[page]);
    }
    sessionPageFlags[page] = 0;
}
