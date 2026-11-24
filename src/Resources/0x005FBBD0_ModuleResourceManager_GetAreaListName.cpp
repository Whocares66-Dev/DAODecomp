// Candidate for 0x005FBBD0 ModuleResourceManager::GetAreaListName.
#include "RIMTreeManager.h"

class ModuleResourceManager {
public:
    char pad0[0x7C];
    RIMTree* currentTree;
    bool GetAreaListName(ECBase::ECString* outName);
};

// FUNCTION: 0x005FBBD0
bool ModuleResourceManager::GetAreaListName(ECBase::ECString* outName)
{
    RIMTree* pRVar1 = currentTree;
    if (pRVar1 != 0) {
        *outName = pRVar1->name;
        return true;
    }
    return false;
}
