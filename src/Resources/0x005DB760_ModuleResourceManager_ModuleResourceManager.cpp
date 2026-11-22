#include "RIMTreeManager.h"  // verified class header (tools/adopt.py)

template<> std::vector<std::wstring>::~vector();

class __declspec(novtable) ModuleResourceManager : public RIMTreeManager {
public:
    std::wstring loadedModuleName;
    RIMTree* currentTree;
    bool resourcesLoaded;
    bool rulesLoaded;
    std::vector<std::wstring> packageNames;
    ~ModuleResourceManager();
};

// FUNCTION: 0x005DB760
ModuleResourceManager::~ModuleResourceManager()
{
}


