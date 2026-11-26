// Candidate for 0x005ECF00 AddInsManager::ReleaseFolderSource.
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"

namespace ECResMan {

ResMan* __cdecl Manager();
}

class AddInsManager {
public:
    static bool __stdcall ReleaseFolderSource(const ECBase::ECString& addInName);
};

// FUNCTION: 0x005ECF00
bool __stdcall AddInsManager::ReleaseFolderSource(const ECBase::ECString& addInName)
{
    bool failed;
    failed = !ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"ADDINS:") + addInName);
    if (failed) {
        failed = !ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"BUILD_ADDINS:") + addInName);
        if (failed) {
            return false;
        }
    }
    return true;
}
