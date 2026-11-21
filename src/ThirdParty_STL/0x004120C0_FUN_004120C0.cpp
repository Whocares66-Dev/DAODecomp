#include <locale>
#include <iterator>
// Reads a long integer from a wide stream iterator.
// FUNCTION: 0x004120C0 std::num_get<wchar_t,std::istreambuf_iterator<wchar_t> >::do_get
template class std::num_get<wchar_t, std::istreambuf_iterator<wchar_t> >;
