// Keep the library string typedef distinct from CNetLayer's ABI declaration.
#define wstring LibraryWString
#include "ECBase/ECString.h"
#undef wstring

#include <CNetLayer.h>
// FUNCTION: 0x00A350B0
int CNetLayer::FormatSessionEntryString(int index, void* buffer)
{
    int* entry = (int*)GetSessionListEntry(index);
    if (entry != 0) {
        int text;
        if (*(unsigned int*)((char*)entry + 0x88) >= 8)
            text = entry[0x74 / 4];
        else
            text = (int)entry + 0x74;
        ECBase::ECString::Format(buffer, (unsigned short*)L"%ls", text);
        return 1;
    }
    return 0;
}
