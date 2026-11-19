class CNetLayerSessionListEntry {
public:
    char pad0[0x60];
    int mark;
    char pad1[0x8c - 0x64];
};

class CNetLayer {
public:
    void SetSessionEntryMark(unsigned int index, int value);
private:
    char pad0[0x43188];
    CNetLayerSessionListEntry* sessionEntries;
    int pad1[(0x431a0 - 0x4318c) / 4];
    unsigned int sessionPageSize;
    int sessionPageFlags[4];
};

// FUNCTION: 0x00A356C0
void CNetLayer::SetSessionEntryMark(unsigned int index, int value)
{
    if (value == 1)
        sessionPageFlags[index / sessionPageSize] = 1;
    sessionEntries[index].mark = value;
}
