#include <locale>
// Converts wide characters to multibyte output using the codecvt locale and state.
// FUNCTION: 0x00575970 std::codecvt<wchar_t,char,int>::do_out
std::codecvt<wchar_t,char,int>* make_codecvt() { return new std::codecvt<wchar_t,char,int>(); }
