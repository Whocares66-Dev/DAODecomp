// best attempt, score 8 (0 = match), Claude Haiku 5.5: NAME: 0x004C8F90 kernel32.dll!RemoveDirectoryW cannot be declared under that library name (dotted DLL prefix); the candidate matches all 42 bytes (score 8 = only the 2 import-name reference checks fail, call targets at +0x0e and +0x1e are right at 0xada104). Declared as plain RemoveDirectoryW from windows.h; #undef RemoveDirectory needed because windows.h macro-maps RemoveDirectory to RemoveDirectoryA. Layout: path is a std::wstring-like with capacity at +0x18 (>=8 means heap pointer at +4, else inline buffer at +4). Needs the checker's name comparison to accept kernel32.dll!RemoveDirectoryW for a bare Win32 import.
// Candidate for 0x004C8F90 ECFileAccess::RemoveDirectory. Check: python tools/daocheck.py <this file>
#include <windows.h>
#undef RemoveDirectory

namespace std {
struct wstring {
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    int unk14;
    unsigned capacity;
};
}

namespace ECFileAccess {
bool RemoveDirectory(std::wstring* path);
}

// FUNCTION: 0x004C8F90
bool ECFileAccess::RemoveDirectory(std::wstring* path)
{
    BOOL r;
    if (path->capacity >= 8) {
        r = RemoveDirectoryW(path->ptr);
    } else {
        r = RemoveDirectoryW(path->buf);
    }
    if (r) {
        return true;
    }
    return false;
}
