#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
class NarrowString : public std::wstring {
public:
    NarrowString(const char* text);
};
}
// FUNCTION: 0x004C4140
ECBase::NarrowString::NarrowString(const char* text) : std::wstring(std::allocator<wchar_t>()) {
    if (text && *text) {
        std::string value(text);
        assign(value.begin(), value.end());
    }
}
