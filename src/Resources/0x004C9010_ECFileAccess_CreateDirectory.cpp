#include <windows.h>

namespace std {
struct wstring {
    int unk0[7];
    ~wstring();
    wstring substr(unsigned pos, unsigned count);
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    wchar_t* ptr4;
    int unk8[3];
    unsigned size14;
    unsigned cap18;
    bool operator==(const wchar_t* text);
    int Find(const wchar_t* text, int start);
};
}

namespace ECFileAccess {
bool __cdecl CreateDirectory(const std::wstring& path, bool recursive);
}

// FUNCTION: 0x004C9010
bool __cdecl ECFileAccess::CreateDirectory(const std::wstring& pathRef, bool recursive)
{
    void* path = (void*)&pathRef;
    ECBase::ECString* s = (ECBase::ECString*)path;
    if (s->operator==(L".\\")) {
        return false;
    }
    bool bl = true;
    if (!recursive) {
        const wchar_t* p;
        if (s->cap18 >= 8) {
            p = s->ptr4;
        } else {
            p = (const wchar_t*)&s->ptr4;
        }
        BOOL ok = CreateDirectoryW(p, 0);
        if (ok == 0 && GetLastError() != 0xb7) {
            bl = false;
        }
    } else {
        int idx = s->Find(L"\\", 0);
        if (idx == -1) {
            bl = CreateDirectory(pathRef, false);
        } else {
            if (idx == 0) {
                idx = s->Find(L"\\", 2);
            }
            while (idx != -1) {
                idx = s->Find(L"\\", idx + 1);
                bl = CreateDirectory(((std::wstring*)path)->substr(0, idx), false);
            }
        }
    }
    return bl;
}
