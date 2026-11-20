#include <algorithm>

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

namespace std {
// Explicit specialization: the library's std::fill<OnlineRec84*,OnlineRec84> body is the loop itself, not a jump to _Fill
// (as std::fill<PrereqItem*,PrereqItem> at 0x00478740).
template<> void fill<OnlineRec84*, OnlineRec84>(OnlineRec84* first, OnlineRec84* last, const OnlineRec84& value) {
    if (first != last) do { *first = value; ++first; } while (first != last);
}
}
// FUNCTION: 0x00478780 std::fill<OnlineRec84*,OnlineRec84>
