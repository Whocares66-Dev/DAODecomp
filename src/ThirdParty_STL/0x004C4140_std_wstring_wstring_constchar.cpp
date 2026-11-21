#include <string>
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const char* text);
};
}
// FUNCTION: 0x004C4140
ECBase::ECString::ECString(const char* text) {
    if (text && *text) {
        std::string value(text);
        assign(value.begin(), value.end());
    }
}
