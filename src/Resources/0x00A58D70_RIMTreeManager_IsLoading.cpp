// Candidate for 0x00A58D70 RIMTreeManager::IsLoading. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Core {
public:
    template<class T> bool VectorContains(T* value);
};

class RIMTreeManager {
public:
    int pad0[0x1c / 4];
    Core loadingTrees;  // +0x1c
    bool IsLoading(unsigned int treeId);
};

// FUNCTION: 0x00A58D70
bool RIMTreeManager::IsLoading(unsigned int treeId) {
    bool found = loadingTrees.VectorContains<unsigned int>(&treeId);
    return found ? true : false;
}
