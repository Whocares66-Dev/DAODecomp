#include <string>

namespace ECBase {
class ECString {
public:
    std::wstring text;
    int unk1C;
    ECString& operator=(const ECString& right);
};
}

// The game wrapper operator=s the embedded wide string and returns its own address.
// FUNCTION: 0x004C2AB0
ECBase::ECString& ECBase::ECString::operator=(const ECString& right)
{
    text.operator=(right.text);
    return *this;
}
