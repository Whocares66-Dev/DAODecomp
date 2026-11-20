#include <memory>
namespace std { struct wstring { int data[7]; wstring(const wstring&); ~wstring(); }; }
struct Elem44 { std::wstring text; int unk1C, unk20, unk24; unsigned char unk28, unk29, unk2A, unk2B; };
// FUNCTION: 0x005EE1E0 std::_Uninit_copy<Elem44*>
template Elem44* std::_Uninit_copy(Elem44*, Elem44*, Elem44*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
