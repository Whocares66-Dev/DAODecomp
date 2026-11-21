#include <string>
namespace ECBase {
class ECString {
public:
    std::wstring text;
    void Assign(const char* s);
};
}
// FUNCTION: 0x004C4430
void ECBase::ECString::Assign(const char* s)
{
    if (!s || !*s) {
        text.erase();
        return;
    }
    std::string tmp(s);
    text.assign(tmp.begin(), tmp.end());
}
