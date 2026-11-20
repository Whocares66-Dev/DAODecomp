#include <algorithm>

struct CodexEntry {
    int pad0[8];
    unsigned key;
};

struct CodexEntryNameLess {
    bool operator()(CodexEntry* a, CodexEntry* b) const;
};

// FUNCTION: 0x006EF420 std::_Median<CodexEntry**,CodexEntryNameLess>
template void std::_Median<CodexEntry**, CodexEntryNameLess>(
    CodexEntry**, CodexEntry**, CodexEntry**, CodexEntryNameLess);
