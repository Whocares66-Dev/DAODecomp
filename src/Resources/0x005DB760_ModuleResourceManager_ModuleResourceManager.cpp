#include "RIMTreeManager.h"  // verified class header (tools/adopt.py)

template<> std::vector<ECBase::ECString>::~vector();

class __declspec(novtable) ModuleResourceManager : public RIMTreeManager {
public:
    ECBase::ECString loadedModuleName;
    RIMTree* currentTree;
    bool resourcesLoaded;
    bool rulesLoaded;
    std::vector<ECBase::ECString> packageNames;
    ~ModuleResourceManager();
};

// FUNCTION: 0x005DB760
ModuleResourceManager::~ModuleResourceManager()
{
}


