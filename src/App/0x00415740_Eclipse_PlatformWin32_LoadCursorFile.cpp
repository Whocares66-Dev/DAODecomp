#include <windows.h>
#include "ECBase/ECString.h"
#include "WStringMap.h"
class String : public ECBase::ECString { public: ECBase::ECString ToLowerAscii(); };
// ECFileAccess::Aliases is declared in Resources.h, which still carries its own string types: what this function uses.
namespace ECFileAccess { class Aliases { public: static Aliases* Get(); ECBase::ECString Path(const ECBase::ECString&); }; }
namespace Eclipse { class PlatformWin32 { public: void LoadCursorFile(String*); char pad0[0x64]; WStringMap<void*> cursors; }; }
// FUNCTION: 0x00415740
void Eclipse::PlatformWin32::LoadCursorFile(String* name) {
    ECBase::ECString file = ECFileAccess::Aliases::Get()->Path(ECBase::ECString(L"CURSORS:") + name->ToLowerAscii());
    void* cursor = LoadImageW(NULL, file.c_str(), 2, 0, 0, 0x10);
    if (!cursor) GetLastError();
    cursors.Insert(name->ToLowerAscii(), cursor);
}
