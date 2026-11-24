// Candidate for 0x005ECB30 AddInsManager::AddFolderSource.
#include "ECBase/ECString.h"


namespace ECResMan {
class ResMan {
public:
    char AddSource(const ECBase::ECString& name, bool flag, int priority, unsigned a, unsigned b, unsigned c, unsigned d);
};
ResMan* __cdecl Manager();
}

class AddInsManager {
public:
    static bool __stdcall AddFolderSource(const ECBase::ECString& addInName, const ECBase::ECString& subfolder, int priority, bool flag);
};

// FUNCTION: 0x005ECB30
bool __stdcall AddInsManager::AddFolderSource(const ECBase::ECString& addInName, const ECBase::ECString& subfolder, int priority, bool flag)
{
    bool result = false;
    if (flag) {
        bool ok = ECResMan::Manager()->AddSource((ECBase::ECString(L"ADDINS:") + addInName + L"\\" + subfolder), true, priority, 0, 0, 0, 0) != 0;
        if (ok) {
            result = true;
        } else {
            ok = ECResMan::Manager()->AddSource((ECBase::ECString(L"BUILD_ADDINS:") + addInName + L"\\" + subfolder), true, priority + 10000, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    } else {
        bool ok = ECResMan::Manager()->AddSource((ECBase::ECString(L"ADDINS:") + addInName + L"\\" + subfolder), false, priority, 0, 0, 0, 0) != 0;
        if (ok) {
            result = true;
        } else {
            ok = ECResMan::Manager()->AddSource((ECBase::ECString(L"BUILD_ADDINS:") + addInName + L"\\" + subfolder), false, priority + 10000, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    }
    return result;
}
