class CNetLayerSessionListEntry {
public:
    ~CNetLayerSessionListEntry();
    int pad[0x8c / 4];
};

class CNetLayer {
public:
    int StopSessionListing();
private:
    int pad0[0x43170 / 4];
    int sessionListingActive;
    int pad1[(0x43188 - 0x43174) / 4];
    CNetLayerSessionListEntry* sessionEntries;
    int pad2[(0x4319c - 0x4318c) / 4];
    unsigned int sessionEntryCount;
};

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
