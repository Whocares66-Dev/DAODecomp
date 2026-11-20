#include <algorithm>
#include <string>
class Buffer40 {
public:
    char data[0x40];
    Buffer40* FUN_0041E130(const char* src);
    Buffer40& operator=(const Buffer40& o) { FUN_0041E130((const char*)&o); return *this; }
};
struct OnlineRec84 { Buffer40 a; Buffer40 b; int c; };
// FUNCTION: 0x004757D0 std::_Copy_backward_opt<OnlineRec84*,OnlineRec84*>
template OnlineRec84* __cdecl std::_Copy_backward_opt(OnlineRec84*, OnlineRec84*, OnlineRec84*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
