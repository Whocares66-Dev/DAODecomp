#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)


#include <CNetLayer.h>

// FUNCTION: 0x00A34F00
int CNetLayer::StopSessionListing()
{
    if (sessionListingActive == 0)
        return 0;
    CNetLayerSessionListEntry* entries = sessionEntries;
    sessionListingActive = 0;
    if (entries != 0)
        delete[] entries;
    sessionEntries = 0;
    sessionEntryCount = 0;
    return 1;
}
