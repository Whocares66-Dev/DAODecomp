#include <windows.h>
#include "ECBase/ECString.h"
#pragma inline_depth(0)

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
        if (s->_Myres >= 8) {
            p = s->heap;
        } else {
            p = (const wchar_t*)s->buffer;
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



