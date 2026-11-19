class CNetLayerSessionListEntry {
public:
    ~CNetLayerSessionListEntry();
private:
    int pad0[0x8c / 4];
};

class CNetLayer {
public:
    void ClearSessionList();
private:
    char pad0[0x43174];
    int sessionListingMode;
    int pad1[(0x43188 - 0x43178) / 4];
    CNetLayerSessionListEntry* sessionEntries;
    int pad2[(0x4319c - 0x4318c) / 4];
    unsigned int sessionEntryCount;
};

// FUNCTION: 0x00A34F70
void CNetLayer::ClearSessionList()
{
    if (sessionEntries != 0)
        delete[] sessionEntries;
    sessionEntries = 0;
    sessionEntryCount = 0;
    sessionListingMode = 0;
}
