#include <locale>
#include <iterator>
// Parses an signed 64-bit integer from a wide stream.
// FUNCTION: 0x00412560 std::num_get<wchar_t>::do_get
template class std::num_get<wchar_t, std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > >;
