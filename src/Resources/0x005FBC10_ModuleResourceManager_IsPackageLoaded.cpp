#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
class ModuleResourceManager {
public:
    char pad0[0x84];
    ECBase::ECDynArray<ECBase::ECString> packageNames;
    bool IsPackageLoaded(void* name);
};

// FUNCTION: 0x005FBC10
bool ModuleResourceManager::IsPackageLoaded(void* name)
{
    ECBase::ECString lower = ((ECBase::ECString*)name)->ToLowerAscii();
    for (unsigned idx=0; idx<packageNames.size(); ++idx) {
        if (lower == ((ECBase::ECString*)&packageNames[idx])->ToLowerAscii()) return true;
    }
    return false;
}
