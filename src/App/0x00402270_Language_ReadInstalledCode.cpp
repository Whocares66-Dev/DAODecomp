#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
struct ECString : std::wstring {
    void Assign(const wchar_t* s);
};
}

class Language {
public:
    static ECBase::ECString __stdcall ReadInstalledCode();
};

// FUNCTION: 0x00402270
ECBase::ECString __stdcall Language::ReadInstalledCode() {
    ECBase::ECString result;
    HKEY key;
    DWORD len = 0x100;
    DWORD type = 1;
    wchar_t value[256];
    if (RegOpenKeyExW((HKEY)0x80000002, L"SOFTWARE\\BioWare\\Dragon Age", 0, 1, &key) == 0) {
        LONG q = RegQueryValueExW(key, L"Language", 0, &type, (LPBYTE)value, &len);
        RegCloseKey(key);
        if (q == 0 && len - 1 <= 0xff) {
            result.Assign(value);
        }
    }
    return result;
}
