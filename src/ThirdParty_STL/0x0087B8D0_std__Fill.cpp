#include <algorithm>
namespace std { class wstring { int pad[7]; public: wstring& operator=(const wstring&); }; }
namespace InputMapper {
struct Entry {
    int unk0;
    int unk4;
    std::wstring unk8;
    unsigned char unk24;
};
}
// FUNCTION: 0x0087B8D0 std::_Fill<InputMapper::Entry*,InputMapper::Entry>
template void std::_Fill(InputMapper::Entry*, InputMapper::Entry*, const InputMapper::Entry&);
