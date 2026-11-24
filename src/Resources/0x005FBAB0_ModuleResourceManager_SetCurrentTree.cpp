#include "RIMTreeManager.h"  // verified class header (tools/adopt.py)
namespace std {


}





class ModuleResourceManager : public RIMTreeManager {
public:
    ECBase::ECString loadedModuleName;
    RIMTree* currentTree;
    bool resourcesLoaded;
    bool rulesLoaded;
    std::vector<ECBase::ECString> packageNames;
    bool SetCurrentTree(void* name);
};

// FUNCTION: 0x005FBAB0
bool ModuleResourceManager::SetCurrentTree(void* name)
{
    RIMTree* node = FindNode(name);
    if (node != 0) {
        if (!node->AreAllRimsLoaded()) {
            RIMTree* cur = currentTree;
            RIMTree* p = node->parent;
            if (cur != 0 && cur != p) {
                Unload(cur);
            }
            RequestLoad(p);
            currentTree = p;
            Update(0.0f);
            return true;
        }
    }
    return false;
}
