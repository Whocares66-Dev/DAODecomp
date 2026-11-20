#include <memory>
#include <algorithm>
struct GFxValue { int a,b; struct D { int c,d; } data; GFxValue(const GFxValue& o) : a(o.a), data(o.data) {} };
// FUNCTION: 0x00518C60 std::_Uninit_copy<GFxValue>
template GFxValue* std::_Uninit_copy<GFxValue*, GFxValue*>(GFxValue*, GFxValue*, GFxValue*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
