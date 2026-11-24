#pragma strict_gs_check(on)
#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const ECBase::ECString& Find(const ECBase::ECString& name);
    ECBase::ECString Path(const ECBase::ECString& name);
};
}

extern int DAT_00AF0440;
extern int DAT_00AF0454;

class OnlineFeatures {
public:
    void SaveTermsOfService(void* text);
};

// FUNCTION: 0x00475A60
void OnlineFeatures::SaveTermsOfService(void* text)
{
    ECBase::ECString full = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"TOS.txt";
    ECFileAccess::FileAccess* file = new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(full), DAT_00AF0440, DAT_00AF0454, 2);
    if (file != 0) {
        if (file->handle != INVALID_HANDLE_VALUE) {
            ECBase::ECString data((const char*)text);
            file->Write(text, data.size(), 1);
        }
        delete file;
    }
}
