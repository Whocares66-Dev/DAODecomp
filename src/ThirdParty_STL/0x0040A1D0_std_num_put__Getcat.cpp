#include <locale>
#include <iterator>
// Initializes the wide-character num_put facet when needed.
// FUNCTION: 0x0040A1D0 std::num_put<wchar_t,std::ostreambuf_iterator<wchar_t,std::char_traits<wchar_t>>>::_Getcat
typedef std::num_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > NP;
size_t (__cdecl *force_getcat)(const std::locale::facet **) = &NP::_Getcat;
