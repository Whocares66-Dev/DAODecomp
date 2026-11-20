#include <algorithm>
#include <memory>

// Buffer40: 0x40 bytes of char data; FUN_0041E130 is its copy from a char pointer (matched elsewhere).
class Buffer40 {
public:
    char data[0x40];
    Buffer40* FUN_0041E130(const char* src);
    Buffer40& operator=(const Buffer40& o) {
        FUN_0041E130((const char*)&o);
        return *this;
    }
};

// OnlineRec84: two 0x40-byte buffers, then an int at +0x80 (size 0x84); implicit copy assignment.
struct OnlineRec84 {
    Buffer40 a;
    Buffer40 b;
    int c;
};

// FUNCTION: 0x00475570 std::_Copy_opt<OnlineRec84*,OnlineRec84*>
template OnlineRec84* std::_Copy_opt(OnlineRec84*, OnlineRec84*, OnlineRec84*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
