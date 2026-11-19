#include <windows.h>

namespace std {
    class wstring {
    public:
        int pad[7];
        ~wstring();
        unsigned int rfind(wchar_t c);
        wstring substr(unsigned int pos, unsigned int n);
        void operator=(const wstring& other);
    };
}

// FUNCTION: 0x0052BEC0
void __cdecl StripPathAndExtension(std::wstring* s)
{
    unsigned int dot = s->rfind(L'.');
    if ((int)dot > 0) {
        *s = s->substr(0, dot);
    }
    int slash = (int)s->rfind(L'\\') + 1;
    if (slash > 0) {
        *s = s->substr((unsigned int)slash, 0xffffffff);
    }
}
