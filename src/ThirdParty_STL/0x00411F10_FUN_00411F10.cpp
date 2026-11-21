#include <locale>
#include <iterator>
// Reads an unsigned long from a wide-character stream.
// FUNCTION: 0x00411F10 std::num_get<wchar_t>::do_get
template class std::num_get<wchar_t, std::istreambuf_iterator<wchar_t> >;
