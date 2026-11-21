#include <iterator>
#include <istream>
#include <locale>
typedef std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > Iter;
// Extracts an unsigned long from a wide-character stream.
// FUNCTION: 0x00412250 std::num_get<wchar_t,std::istreambuf_iterator<wchar_t,std::char_traits<wchar_t> > >::do_get
template Iter std::num_get<wchar_t, Iter>::do_get(Iter, Iter, std::ios_base&, std::ios_base::iostate&, unsigned long&) const;
