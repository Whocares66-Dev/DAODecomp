#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    void* append(const wchar_t* ptr);
    char FUN_004C0E80(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Right(int count);
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

namespace Eclipse {
class NamedWStringMap {
public:
    void* FUN_006003E0(std::wstring* key);
    int pad[11];
};

class PlatformWin32 {
public:
    void SetCursorByName(String* name);

    char pad0[0x5E];
    bool cursorHeld;
    char pad1[0x64 - 0x5F];
    NamedWStringMap cursors;
    void* currentCursor;
    char pad2[0x9C - 0x94];
    bool cursorInside;
};
}

// FUNCTION: 0x00415490
void Eclipse::PlatformWin32::SetCursorByName(String* name)
{
    if (cursorInside && !cursorHeld) {
        std::wstring local_2c = name->ToLowerAscii();
        char hasCur;
        hasCur = ((ECBase::ECString*)&local_2c)->Right(4).FUN_004C0E80(L".cur");
        if (hasCur) {
            local_2c.append(L".cur");
        }
        void** p = (void**)cursors.FUN_006003E0(&local_2c);
        HCURSOR hCursor = (HCURSOR)*p;
        if (hCursor != 0 && hCursor != currentCursor) {
            SetCursor(hCursor);
            currentCursor = hCursor;
        }
    }
}
