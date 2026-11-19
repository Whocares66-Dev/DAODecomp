// Candidate for 0x00A58D50 RIMTreeManager::IsLoaded. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
class VectorUInt {
public:
    template<class T> unsigned char VectorContains(T *value);
};
}

class RIMTreeManager {
public:
    int pad0[0xC / 4];
    Core::VectorUInt loadedTrees;   // +0x0C (RIMTreeManager_data.loadedTrees)
    bool IsLoaded(unsigned int treeId);
};

// FUNCTION: 0x00A58D50
bool RIMTreeManager::IsLoaded(unsigned int treeId)
{
    bool found = loadedTrees.VectorContains<unsigned int>(&treeId);
    return found;
}
