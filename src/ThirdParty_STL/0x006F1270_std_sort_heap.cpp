#include <algorithm>

class CodexEntry { public: int unk0; };
struct CodexEntryNameLess {
    unsigned char unk0;
    bool operator()(CodexEntry* const& a, CodexEntry* const& b) const { return a->unk0 < b->unk0; }
};

// FUNCTION: 0x006F1270 std::_Sort_heap<CodexEntry**,CodexEntryNameLess>
template void std::_Sort_heap<CodexEntry**, CodexEntryNameLess>(CodexEntry**, CodexEntry**, CodexEntryNameLess);
