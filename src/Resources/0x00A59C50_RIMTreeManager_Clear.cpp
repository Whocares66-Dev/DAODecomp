namespace ECBase {
template<class T>
class ECDynArray {
public:
    int pad[4];
    void Clear(bool releaseStorage);
    void DeleteAll(bool releaseStorage);
};
}

namespace ECMemory {
void operator_delete(void* p);
}

class RIMTree {
public:
    ~RIMTree();
};

class RIMTreeManager {
public:
    int pad0[2];
    RIMTree* rootTree;                                  // +0x8
    ECBase::ECDynArray<unsigned int> loadedTrees;       // +0xC
    ECBase::ECDynArray<unsigned int> loadingTrees;      // +0x1C
    ECBase::ECDynArray<unsigned int> queuedTrees;       // +0x2C
    ECBase::ECDynArray<unsigned int> unloadingTrees;    // +0x3C
    int pad1;                                           // +0x4C
    ECBase::ECDynArray<RIMTree*> childTrees;            // +0x50
    void Clear();
};

// FUNCTION: 0x00A59C50
void RIMTreeManager::Clear()
{
    if (rootTree != 0) {
        loadedTrees.Clear(false);
        loadingTrees.Clear(false);
        queuedTrees.Clear(false);
        unloadingTrees.Clear(false);
        RIMTree* t = rootTree;
        if (t != 0) {
            t->~RIMTree();
            ECMemory::operator_delete(t);
        }
        rootTree = 0;
        childTrees.DeleteAll(false);
    }
}
