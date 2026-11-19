extern int DAT_00B58DF4;

class CNetLayerSessionListEntry {
public:
    int endpointId;
    int pad0[(0x8c - 4) / 4];
};

class CNetLayer {
public:
    void* GetSessionListEntry(unsigned int index);
private:
    int pad0[0x43188 / 4];
    CNetLayerSessionListEntry* sessionEntries;
    int pad1[(0x4319c - 0x4318c) / 4];
    unsigned int sessionEntryCount;
};

// FUNCTION: 0x00A33F00
void* CNetLayer::GetSessionListEntry(unsigned int index)
{
    if (index >= sessionEntryCount ||
        sessionEntries[index].endpointId == DAT_00B58DF4)
        return 0;
    return sessionEntries + index;
}
