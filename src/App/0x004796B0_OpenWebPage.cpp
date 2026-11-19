#include <windows.h>

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, int pos);
};
}

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

// FUNCTION: 0x004796B0
bool __stdcall OpenWebPage(std::wstring url)
{
    if (((ECBase::ECString*)&url)->Find(L"http", 0) >= 0) {
        const wchar_t* file = (unsigned)url.pad[6] >= 8
            ? (const wchar_t*)url.pad[1]
            : (const wchar_t*)&url.pad[1];
        if ((unsigned)ShellExecuteW(0, L"open", file, 0, 0, 5) > 0x20) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}
