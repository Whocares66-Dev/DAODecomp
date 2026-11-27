#include "Rec54.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



// FUNCTION: 0x007B1AE0
Rec54::Rec54(const Rec54& src) : str00(src.str00), str1C(src.str1C), str38(src.str38) {
}
