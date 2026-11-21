#define _SECURE_SCL 0
#include <string>
namespace ECBase {
class ECString {
public:
    std::wstring text;
    wchar_t operator[](unsigned index) const;
};
}
// The caller supplies its ECString tag and compares the returned character.
// FUNCTION: 0x00403DD0
wchar_t ECBase::ECString::operator[](unsigned index) const
{
    if (index <= text.size())
        return text[index];
    return 0;
}

