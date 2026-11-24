#include <windows.h>

#include "ECBase/ECString.h"


#include "WStringMap.h"

namespace Eclipse {
class PlatformWin32 {
public:
    void SetCursorByName(ECBase::ECString* name);

    char pad0[0x5E];
    bool cursorHeld;
    char pad1[0x64 - 0x5F];
    WStringMap<void*> cursors;
    void* currentCursor;
    char pad2[0x9C - 0x94];
    bool cursorInside;
};
}

// FUNCTION: 0x00415490
void Eclipse::PlatformWin32::SetCursorByName(ECBase::ECString* name)
{
    if (cursorInside && !cursorHeld) {
        ECBase::ECString local_2c = name->ToLowerAscii();
        char hasCur;
        hasCur = local_2c.Right(4) != L".cur";
        if (hasCur) {
            local_2c.append(L".cur");
        }
        void** p = &cursors.GetOrDefault(local_2c);
        HCURSOR hCursor = (HCURSOR)*p;
        if (hCursor != 0 && hCursor != currentCursor) {
            SetCursor(hCursor);
            currentCursor = hCursor;
        }
    }
}
