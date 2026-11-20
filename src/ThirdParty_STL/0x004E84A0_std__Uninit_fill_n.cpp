#include <vector>
struct unk_8byte { int a, b; ~unk_8byte(); };
struct Elem14 { unsigned short value; std::vector<unk_8byte> items; };
// FUNCTION: 0x004E84A0 std::_Uninit_fill_n<Elem14*>
template void std::_Uninit_fill_n(Elem14*, unsigned int, const Elem14&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

