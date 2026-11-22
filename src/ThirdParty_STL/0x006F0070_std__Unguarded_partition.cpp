#include <algorithm>
#include <string>
struct Stub { int unk0[3]; std::wstring value; __declspec(noinline) const std::wstring& Get() const { return value; } };
struct CodexEntry { int pad0[0x58/4]; Stub name; };
struct CodexEntryNameLess {
    __forceinline bool operator()(CodexEntry* const& a, CodexEntry* const& b) const {
        return a->name.Get() < b->name.Get();
    }
};
// FUNCTION: 0x006F0070 std::_Unguarded_partition<CodexEntry**,CodexEntryNameLess>
template std::pair<CodexEntry**, CodexEntry**> std::_Unguarded_partition(CodexEntry**, CodexEntry**, CodexEntryNameLess);


