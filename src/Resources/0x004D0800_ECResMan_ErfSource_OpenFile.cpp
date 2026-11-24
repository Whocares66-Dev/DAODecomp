#include <windows.h>
#include <new>
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

extern int DAT_00AF0444;
extern int DAT_00AF0458;

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    ECBase::ECString Path(void* src);
};
}

namespace ECResMan {

class ResourceSourceData {
public:
    bool FUN_004C0F10(ECBase::ECString* ext, int flags);
};

class ErfSource {
public:
    virtual ~ErfSource();
    int OpenFile();

    char pad0[0x18 - 4];
    int nameSize;
    char pad1[0xb8 - 0x1c];
    ECFileAccess::FileAccess* file;
    char pad2[0xcc - 0xbc];
    bool flag;
};

}

#pragma strict_gs_check(on)
// FUNCTION: 0x004D0800
int ECResMan::ErfSource::OpenFile()
{
    flag = false;
    if (nameSize != 0) {
        ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(reinterpret_cast<char*>(this) + 4);
        int disp = 1;
        bool ok;
        {
            ECBase::ECString ext(L".rim");
            ok = reinterpret_cast<ResourceSourceData*>(reinterpret_cast<char*>(this) + 4)->FUN_004C0F10(&ext, 4);
        }
        if (ok)
            disp = 0;
        file = new ECFileAccess::FileAccess(path, DAT_00AF0444, DAT_00AF0458, disp);
    }
    ECFileAccess::FileAccess* f = file;
    if (f == 0 || f->handle == (void*)-1)
        return 0;
    return 1;
}
