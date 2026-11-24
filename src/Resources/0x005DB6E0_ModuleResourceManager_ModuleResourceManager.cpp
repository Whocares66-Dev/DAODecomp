#include "RIMTreeManager.h"  // verified class header (tools/adopt.py)
namespace std {


}

class RIMTree;



class ModuleResourceManager : public RIMTreeManager {
public:
    ECBase::ECString loadedModuleName;
    RIMTree* currentTree;
    bool resourcesLoaded;
    bool rulesLoaded;
    std::vector<ECBase::ECString> packageNames;
    ModuleResourceManager();
    virtual ~ModuleResourceManager();
};

// FUNCTION: 0x005DB6E0
ModuleResourceManager::ModuleResourceManager() : packageNames(0)
{
    currentTree = 0;
    resourcesLoaded = false;
    rulesLoaded = false;
}
