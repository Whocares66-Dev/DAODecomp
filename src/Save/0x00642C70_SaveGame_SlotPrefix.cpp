// Candidate for 0x00642C70 SaveGame::SlotPrefix.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
};
}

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
        ((std::wstring*)outString)->std::wstring::wstring(L"Slot_");
        return outString;
    case 1:
        ((std::wstring*)outString)->std::wstring::wstring(L"AutoSave_");
        return outString;
    case 2:
        ((std::wstring*)outString)->std::wstring::wstring(L"QuickSave_");
        return outString;
    case 3:
        ((std::wstring*)outString)->std::wstring::wstring(L"PostCampaign_");
        return outString;
    default:
        ((std::wstring*)outString)->std::wstring::wstring(L"");
        return outString;
    }
}
