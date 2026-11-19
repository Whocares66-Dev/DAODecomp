extern int DAT_00B58DF4;

class CNetLayerSessionListEntry {
public:
    int endpointId;
    int pad0[(0x8c - 4) / 4];
};

#include <CNetLayer.h>

// FUNCTION: 0x00A33F00
void* CNetLayer::GetSessionListEntry(unsigned int index)
{
    if (index >= sessionEntryCount ||
        sessionEntries[index].endpointId == DAT_00B58DF4)
        return 0;
    return sessionEntries + index;
}
