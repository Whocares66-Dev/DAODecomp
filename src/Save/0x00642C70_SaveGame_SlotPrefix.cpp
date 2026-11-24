// Candidate for 0x00642C70 SaveGame::SlotPrefix.

#include "ECBase/ECString.h"

class SaveGame {
public:
    static void* __cdecl SlotPrefix(void* outString, int kind);
};

// FUNCTION: 0x00642C70
void* __cdecl SaveGame::SlotPrefix(void* outString, int kind)
{
    volatile int tmp = 0;
    switch (kind) {
    case 0:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"Slot_");
        return outString;
    case 1:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"AutoSave_");
        return outString;
    case 2:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"QuickSave_");
        return outString;
    case 3:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"PostCampaign_");
        return outString;
    default:
        ((ECBase::ECString*)outString)->ECBase::ECString::ECString(L"");
        return outString;
    }
}
