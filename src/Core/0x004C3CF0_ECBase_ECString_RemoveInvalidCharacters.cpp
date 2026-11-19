#include <string.h>
#include <wchar.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int alval;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    unsigned mysize;
    unsigned myres;
    wstring& append(unsigned n, wchar_t c);
    wstring& FUN_004c0830(unsigned pos, unsigned count);
    unsigned size() const { return mysize; }
    wchar_t* _Myptr() { return 8 <= myres ? bx.ptr : bx.buf; }
    wchar_t& operator[](unsigned pos) {
        if (pos > mysize)
            _invalid_parameter_noinfo();
        return _Myptr()[pos];
    }
    void resize(unsigned n) {
        if (n <= mysize)
            FUN_004c0830(n, 0xffffffff);
        else
            append(n - mysize, 0);
    }
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    bool RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation);
};
}

// FUNCTION: 0x004C3CF0
bool ECBase::ECString::RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation)
{
    bool removed = false;
    if (text.size() == 0)
        return false;
    unsigned n = text.size();
    wchar_t allowed[128];
    if (lowercase)
        wcscpy(allowed, L"abcdefghijklmnopqrstuvwxyz0123456789'_-");
    else
        wcscpy(allowed, L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
    if (addAtDot)
        wcscat(allowed, L"@.");
    if (addPunctuation)
        wcscat(allowed, L".',_- ");
    for (unsigned i = 0; i < n; ++i) {
        if (lowercase && text[i] >= L'A' && text[i] <= L'Z')
            text[i] = text[i] + L' ';
        if (!wcschr(allowed, text[i])) {
            for (unsigned j = i; j < n; ++j)
                text[j] = text[j + 1];
            --i;
            --n;
            removed = true;
        }
    }
    if (removed)
        text.resize(n);
    return removed;
}
