class CNetLayerSessionListEntry {
public:
    char pad0[0x60];
    int mark;
    char pad1[0x8c - 0x64];
};

#include <CNetLayer.h>

// FUNCTION: 0x00A356C0
void CNetLayer::SetSessionEntryMark(unsigned int index, int value)
{
    if (value == 1)
        sessionPageFlags[index / sessionPageSize] = 1;
    sessionEntries[index].mark = value;
}
