#include <locale>
#include <iterator>
// Formats an unsigned long through the wide-character output facet.
// FUNCTION: 0x00411470 std::num_put<wchar_t>::do_put
template std::num_put<wchar_t>::iter_type std::num_put<wchar_t>::do_put(std::num_put<wchar_t>::iter_type, std::ios_base&, wchar_t, unsigned long) const;
