// Candidate for 0x005C1070 FMODFileOpenCallback.

#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
extern int DAT_00af0444;
extern int DAT_00af0458;

namespace ECResMan {
class ResMan {
public:
    bool ResolveFilePath(ECBase::ECString& inOutName);
};
ResMan* Manager();
}

namespace ECFileAccess {
class Aliases {
public:
    static unsigned int Get();
    ECBase::ECString Path(const ECBase::ECString& name);
};
}

class FMODFileHandle {
public:
    FMODFileHandle();
    ~FMODFileHandle();
    ECFileAccess::FileAccess* stream0;
    int unk4;
    int unk8;
    unsigned int size0C;
    int unk10;
};

#pragma strict_gs_check(on)
// FUNCTION: 0x005C1070
int __stdcall FMODFileOpenCallback(const char* name, unsigned int unused, unsigned int* outSize, FMODFileHandle** outHandle, unsigned int* outMarker)
{
    if (name != 0) {
        FMODFileHandle* h = new FMODFileHandle();
        h->stream0 = 0;
        h->unk8 = 0;
        ECBase::ECString wname(name);
        ECResMan::Manager()->ResolveFilePath(wname);
        ECBase::ECString path = ((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Path(wname);
        ECFileAccess::FileAccess* fa = new ECFileAccess::FileAccess(path, DAT_00af0444, DAT_00af0458, 2);
        h->stream0 = fa;
        if (h->stream0->handle == INVALID_HANDLE_VALUE) {
            delete h->stream0;
            h->stream0 = 0;
            delete h;
        } else {
            *outHandle = h;
            unsigned int size = h->stream0->Size();
            *outSize = size;
            h->size0C = size;
            *outMarker = 0xdeafbeef;
            return 0;
        }
    }
    return 0x17;
}

