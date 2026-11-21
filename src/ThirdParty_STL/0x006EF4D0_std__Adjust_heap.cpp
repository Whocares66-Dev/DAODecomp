#include <algorithm>
#include <string>
struct Stub { char pad[12]; std::wstring text; __declspec(noinline) const std::wstring& GetAddress_0xC() const { return text; } };
struct CodexEntry { char pad[0x58]; Stub name; };
struct CodexEntryNameLess {
    bool operator()(CodexEntry* a, CodexEntry* b) const { const std::wstring& right = b->name.GetAddress_0xC(); const std::wstring& left = a->name.GetAddress_0xC(); return left < right; }
};
// FUNCTION: 0x006EF4D0 std::_Adjust_heap
template void std::_Adjust_heap(CodexEntry**, int, int, CodexEntry*, CodexEntryNameLess);
