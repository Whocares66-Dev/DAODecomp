#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace std {

}

class RIMTree;

namespace Messages {

}

class RIMTreeManager : public Messages::Observable {
public:
    virtual ~RIMTreeManager();
    RIMTree* rootTree;                      // +0x8
    std::vector<RIMTree*> loadedTrees;      // +0xC
    std::vector<RIMTree*> loadingTrees;     // +0x1C
    std::vector<RIMTree*> queuedTrees;      // +0x2C
    std::vector<RIMTree*> unloadingTrees;   // +0x3C
    float unloadTimer;                      // +0x4C
    std::vector<RIMTree*> childTrees;       // +0x50
    void Clear();
};

// FUNCTION: 0x005D8290
RIMTreeManager::~RIMTreeManager()
{
    Clear();
}
