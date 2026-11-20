#include <locale>
// Generates the shift sequence needed to return a conversion state to its default.
// FUNCTION: 0x00575A80 std::codecvt<wchar_t,char,int>::do_unshift
struct UseCodecvt : std::codecvt<wchar_t, char, int> { };
UseCodecvt* make_codecvt() { return new UseCodecvt; }
