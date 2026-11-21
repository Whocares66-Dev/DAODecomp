#include <string>

namespace ECBase {
class ECString {
public:
    std::wstring text;
    int unk1C;
    ECString& append(const ECString& right);
};
}

// The game wrapper appends the embedded wide string and returns its own address.
// FUNCTION: 0x004C36A0
ECBase::ECString& ECBase::ECString::append(const ECString& right)
{
    text.append(right.text);
    return *this;
}
