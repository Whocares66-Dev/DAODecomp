#include <memory>
#include <algorithm>
struct GFxValue { int a,b; struct D { int c,d; } data; GFxValue(const GFxValue& o) : a(o.a), data(o.data) {} };
// FUNCTION: 0x00518DC0 std::_Uninit_fill_n<GFxValue>
template void std::_Uninit_fill_n<GFxValue*, unsigned int, GFxValue>(GFxValue*, unsigned int, const GFxValue&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
