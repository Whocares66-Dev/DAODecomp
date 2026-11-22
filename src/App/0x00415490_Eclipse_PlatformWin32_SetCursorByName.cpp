#include <windows.h>

#include "ECBase/ECString.h"

class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii();
    char FUN_004C0E80(const wchar_t* text);
    ECBase::ECString* FUN_004C36C0(const wchar_t* text);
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

#pragma strict_gs_check(on)
// FUNCTION: 0x00415490
void Eclipse::PlatformWin32::SetCursorByName(String* name)
{
    if (cursorInside && !cursorHeld) {
        ECBase::ECString local_2c = name->ToLowerAscii();
        char hasCur;
        hasCur = static_cast<String&>(local_2c.Right(4)).FUN_004C0E80(L".cur");
        if (hasCur) {
            static_cast<String&>(local_2c).FUN_004C36C0(L".cur");
        }
        void** p = (void**)cursors.FUN_006003E0(&local_2c);
        HCURSOR hCursor = (HCURSOR)*p;
        if (hCursor != 0 && hCursor != currentCursor) {
            SetCursor(hCursor);
            currentCursor = hCursor;
        }
    }
}
