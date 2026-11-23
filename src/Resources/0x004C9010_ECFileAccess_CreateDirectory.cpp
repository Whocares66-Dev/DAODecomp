#include <windows.h>
#include "ECBase/ECString.h"

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString& path, bool recursive);
}

// FUNCTION: 0x004C9010
bool __cdecl ECFileAccess::CreateDirectory(const ECBase::ECString& pathRef, bool recursive)
{
    ECBase::ECString* s = const_cast<ECBase::ECString*>(&pathRef);
    if (s->operator==(L".\\")) {
        return false;
    }
    bool bl = true;
    if (!recursive) {
        const wchar_t* p = s->c_str();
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
                bl = CreateDirectory(s->CheckedSubstring(0, idx), false);
            }
        }
    }
    return bl;
}



