#include <windows.h>

#include "ECBase/ECString.h"


#include "WStringMap.h"

#include "Eclipse/PlatformWin32.h"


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
