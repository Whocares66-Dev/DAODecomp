#include <wchar.h>
namespace std {
struct wstring {
    int pad[5];
    unsigned size;
    unsigned capacity;
    void insert(unsigned position, const wchar_t* text, unsigned length);
};
}
namespace ECBase {
class ECString {
public:
    std::wstring text;
    static wchar_t s_emptyChars[];
    void Insert(const wchar_t* value, unsigned position);
};
}
// FUNCTION: 0x004C25F0
void ECBase::ECString::Insert(const wchar_t* value, unsigned position)
{
    if (!value) value = s_emptyChars;
    if (position <= text.size)
        text.insert(position, value, wcslen(value));
}
