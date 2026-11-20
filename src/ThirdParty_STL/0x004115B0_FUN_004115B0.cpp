#include <locale>
#include <ostream>

typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > WIter;

// FUNCTION: 0x004115B0 std::num_put<wchar_t,std::ostreambuf_iterator<wchar_t,std::char_traits<wchar_t> > >::do_put
template WIter std::num_put<wchar_t, WIter>::do_put(WIter, std::ios_base&, wchar_t, unsigned __int64) const;
