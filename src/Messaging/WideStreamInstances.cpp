#include <istream>

// The wide stream members the message and XML readers call out of line (declared there without a body).

// FUNCTION: 0x004D29A0 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::get
template __declspec(noinline) std::wistream &std::wistream::get(wchar_t &);

// FUNCTION: 0x004EA5A0 std::operator>><wchar_t,std::char_traits<wchar_t> >
template __declspec(noinline) std::wistream &std::operator>><wchar_t, std::char_traits<wchar_t> >(std::wistream &, wchar_t &);
