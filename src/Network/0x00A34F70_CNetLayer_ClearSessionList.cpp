class CNetLayerSessionListEntry {
public:
    ~CNetLayerSessionListEntry();
private:
    int pad0[0x8c / 4];
};

#include <CNetLayer.h>

// FUNCTION: 0x00A34F70
void CNetLayer::ClearSessionList()
{
    if (sessionEntries != 0)
        delete[] sessionEntries;
    sessionEntries = 0;
    sessionEntryCount = 0;
    sessionListingMode = 0;
}
