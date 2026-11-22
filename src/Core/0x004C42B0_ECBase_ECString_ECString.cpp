#include <string>
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const char* text, unsigned n);
};
}
// FUNCTION: 0x004C42B0
ECBase::ECString::ECString(const char* text, unsigned n) {
    if (text && *text) {
        unsigned count = n;
        for (unsigned i = 0; i < n; ++i) { if (!text[i]) { count = i; break; } }
        std::string value(text, count);
        assign(value.begin(), value.end());
    }
}


