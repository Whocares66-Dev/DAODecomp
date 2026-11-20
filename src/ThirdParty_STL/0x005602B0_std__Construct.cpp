#include <memory>
namespace std { struct wstring { wstring(const wstring&); ~wstring(); int pad0[7]; }; }
struct Elem36 {
    unsigned int unk0;
    unsigned char unk4;
    unsigned char unk5;
    std::wstring text;
};
// FUNCTION: 0x005602B0 std::_Construct<Elem36,Elem36>
template void std::_Construct<Elem36, Elem36>(Elem36*, const Elem36&);
