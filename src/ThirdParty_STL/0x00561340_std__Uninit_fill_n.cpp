#include <memory>
namespace std { struct wstring { wstring(const wstring&); ~wstring(); int pad0[7]; }; }
struct Elem36 { unsigned int unk0; unsigned char unk4; unsigned char unk5; std::wstring text; };
namespace std {
template<> void _Construct<Elem36, Elem36>(Elem36*, const Elem36&);
}
// FUNCTION: 0x00561340 std::_Uninit_fill_n
template void stdext::unchecked_uninitialized_fill_n(Elem36*, unsigned int, const Elem36&, std::allocator<Elem36>&);
