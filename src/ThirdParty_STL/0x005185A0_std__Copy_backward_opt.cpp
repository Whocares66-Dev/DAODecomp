#include <algorithm>
#include <iterator>
#include <string.h>
struct GFxValue { int a; int gap; int value[2]; GFxValue& operator=(const GFxValue& x) { a=x.a; memcpy(value,x.value,8); return *this; } };
// FUNCTION: 0x005185A0 std::_Copy_backward_opt<GFxValue*,GFxValue*>
template GFxValue* __cdecl std::_Copy_backward_opt(GFxValue*, GFxValue*, GFxValue*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
