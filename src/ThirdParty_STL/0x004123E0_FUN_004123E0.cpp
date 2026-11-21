#include <locale>
#include <iterator>
#include <istream>
// Extracts a signed 64-bit integer from a wide stream.
// FUNCTION: 0x004123E0 std::num_get<wchar_t>::do_get
template class std::num_get<wchar_t, std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > >;
