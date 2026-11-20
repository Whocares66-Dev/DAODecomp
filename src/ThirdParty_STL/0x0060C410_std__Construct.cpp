#include <memory>
namespace std {
struct wstring {
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    int length;
    unsigned int capacity;
    wstring(const wstring&);
};
}
namespace GUI {
struct SharedMapEntry {
    int unk0;
    int unk4;
    std::wstring name;
    int unk24;
};
}
// FUNCTION: 0x0060C410 std::_Construct<GUI::SharedMapEntry,GUI::SharedMapEntry>
template void std::_Construct<GUI::SharedMapEntry, GUI::SharedMapEntry>(GUI::SharedMapEntry*, const GUI::SharedMapEntry&);
