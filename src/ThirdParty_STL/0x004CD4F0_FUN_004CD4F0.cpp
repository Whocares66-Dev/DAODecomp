#include <memory>
namespace std { struct wstring { int pad[7]; wstring(const wstring&); ~wstring(); }; }
struct Element { std::wstring text; int a,b,c,d,e,f,g; short h; unsigned char i; char j,k; unsigned char l; };
// Constructs repeated copies in an uninitialized range.
// FUNCTION: 0x004CD4F0 std::_Uninit_fill_n
template void std::_Uninit_fill_n(Element*, unsigned, const Element&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
