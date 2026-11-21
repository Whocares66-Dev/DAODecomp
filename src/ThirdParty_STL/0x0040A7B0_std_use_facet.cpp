#include <locale>
#include <iterator>
typedef std::num_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > NP;
// FUNCTION: 0x0040A7B0 std::use_facet
const NP& (__cdecl *force_facet)(const std::locale&) = &std::use_facet<NP>;
