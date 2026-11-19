class CNetLayerSessionListEntry {
public:
    int endpointId;
};

extern int DAT_00B58DF4;

class CNetLayer {
public:
    int HasSessionListEntries();
private:
    int pad0[0x43188 / 4];
    CNetLayerSessionListEntry* sessionEntries;
};

// FUNCTION: 0x00A35660
int CNetLayer::HasSessionListEntries()
{
    if (sessionEntries != 0 && sessionEntries->endpointId != DAT_00B58DF4)
        return 1;
    return 0;
}
