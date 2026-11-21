#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)


#include <CNetLayer.h>

// FUNCTION: 0x00A356C0
void CNetLayer::SetSessionEntryMark(unsigned int index, int value)
{
    if (value == 1)
        sessionPageFlags[index / sessionPageSize] = 1;
    sessionEntries[index].mark = value;
}
