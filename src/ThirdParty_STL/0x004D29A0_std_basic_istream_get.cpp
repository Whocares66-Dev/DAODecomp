// Candidate for 0x004D29A0 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::get. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

// FUNCTION: 0x004D29A0 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::get
#include <istream>
template class std::basic_istream<wchar_t, std::char_traits<wchar_t>>;
