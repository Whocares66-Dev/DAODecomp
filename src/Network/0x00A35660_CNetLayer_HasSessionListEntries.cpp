#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)


extern int DAT_00B58DF4;

#include <CNetLayer.h>

// FUNCTION: 0x00A35660
int CNetLayer::HasSessionListEntries()
{
    if (sessionEntries != 0 && sessionEntries->endpointId != DAT_00B58DF4)
        return 1;
    return 0;
}
