#include "Eclipse/PlatformWin32.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "WStringMap.h"
// ECFileAccess::Aliases is declared in Resources.h, which still carries its own string types: what this function uses.
namespace ECFileAccess { class Aliases { public: static Aliases* Get(); ECBase::ECString Path(const ECBase::ECString&); }; }

// FUNCTION: 0x00415740
void Eclipse::PlatformWin32::LoadCursorFile(ECBase::ECString* name) {
    ECBase::ECString file = ECFileAccess::Aliases::Get()->Path(ECBase::ECString(L"CURSORS:") + name->ToLowerAscii());
    void* cursor = LoadImageW(NULL, file.c_str(), 2, 0, 0, 0x10);
    if (!cursor) GetLastError();
    cursors.Insert(name->ToLowerAscii(), cursor);
}
