#include <algorithm>
#include <string>
struct LocString { const std::wstring& Get() const; };
struct CodexEntry { char pad[0x58]; LocString name; };
struct CodexEntryNameLess {
    bool operator()(CodexEntry* const& a, CodexEntry* const& b) const {
        return a->name.Get() < b->name.Get();
    }
};
// FUNCTION: 0x006EE860 std::_Med3<CodexEntry**,CodexEntryNameLess>
template void std::_Med3(CodexEntry**, CodexEntry**, CodexEntry**, CodexEntryNameLess);

