#include <memory>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
struct Elem36 { unsigned int unk0; unsigned char unk4; unsigned char unk5; std::wstring text; };
// FUNCTION: 0x00560590 std::_Uninit_copy<Elem36*,Elem36*,Elem36*>
template Elem36* std::_Uninit_copy(Elem36*, Elem36*, Elem36*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
