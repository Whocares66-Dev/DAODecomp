#include <windows.h>
#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)

#include "WStringMap.h"

namespace Eclipse {

}

#include "Eclipse/PlatformWin32.h"


// FUNCTION: 0x004169B0
Eclipse::PlatformWin32::~PlatformWin32()
{
    WStringMap<void*>::Iterator i;
    for (cursors.Begin(i); i.valid; cursors.Next(i)) {
        DestroyCursor((HCURSOR)cursors.Value(i));
    }
}

